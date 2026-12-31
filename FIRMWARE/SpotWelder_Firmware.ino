/*
 * Spot Welder Firmware - ATmega328P-AU, 16 MHz
 * Hardware source: Spot-Welder KiCad project supplied by the user.
 *
 * IMPORTANT SAFETY DEFAULTS:
 *   - Welding is DISABLED at compile time by default.
 *   - BQ76905 protection configuration is NOT assumed to be valid.
 *   - WELD_PULSE_US is zero until the pulse has been characterised on the
 *     actual hardware using a safe test setup.
 *
 * Do not enable welding by changing a single flag. Confirm the BQ76905 3S
 * configuration, output polarities, gate-drive waveform, hardware interlock,
 * battery limits and validated pulse settings first. See README.md.
 */

#include <Arduino.h>
#include <Wire.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>

// -----------------------------------------------------------------------------
// BUILD CONFIGURATION - intentionally locked for first power-up
// -----------------------------------------------------------------------------
#define ENABLE_WELDING                  0
#define BQ76905_PROTECTION_CONFIG_VERIFIED 0
#define WELD_PULSE_US                   0UL

// Optional display support. The schematic shows a 4-pin I2C OLED connector,
// but does not identify the OLED controller or resolution. Leave disabled
// until the exact display model is confirmed.
#define USE_SSD1306_OLED                0
#define OLED_I2C_ADDRESS                0x3C

#if ENABLE_WELDING && !BQ76905_PROTECTION_CONFIG_VERIFIED
  #error "Welding locked: verify the BQ76905 3S protection configuration first."
#endif

#if ENABLE_WELDING && (WELD_PULSE_US == 0UL)
  #error "Welding locked: set a validated WELD_PULSE_US value first."
#endif

// Timer1 runs at 2 MHz (16 MHz / 8), giving 0.5 us timer ticks.
// This is a timer implementation limit, NOT a recommended weld duration.
#if WELD_PULSE_US > 30000UL
  #error "WELD_PULSE_US exceeds this firmware's 30 ms timer limit."
#endif

#if USE_SSD1306_OLED
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  #define OLED_WIDTH 128
  #define OLED_HEIGHT 64
  Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
  bool oledReady = false;
#endif

// -----------------------------------------------------------------------------
// PIN MAP - ATmega328P-AU TQFP-32, matching the supplied schematic
// -----------------------------------------------------------------------------
// Arduino pin numbers use the standard ATmega328P / Arduino Uno mapping.
constexpr uint8_t PIN_BUCK_PGOOD = A0;  // PC0, active HIGH when 5 V buck is OK
constexpr uint8_t PIN_BAT_VMON   = A1;  // PC1, BAT_VMON divider input
constexpr uint8_t PIN_BMS_ALERT  = 3;   // PD3 / INT1, open-drain ALERT, active LOW
constexpr uint8_t PIN_TRIGGER    = 2;   // PD2 / INT0, active LOW, J3 pin 1
constexpr uint8_t PIN_WELD_CMD   = 8;   // PB0, active HIGH to request gate drive
constexpr uint8_t PIN_DRIVER_EN  = 9;   // PB1, active HIGH to enable UCC27524

// U1 = ATmega328P-AU. Main 16 MHz crystal is connected to PB6/PB7.
// I2C: PC4/SDA and PC5/SCL (A4/A5) -> PCA9306 level shifter / BQ76905.
constexpr uint8_t BQ76905_I2C_ADDRESS = 0x08; // TI default 7-bit address (0x10 write byte)

// Battery divider from schematic: R6 = 36 kOhm upper, R7 = 12 kOhm lower.
// BAT_VMON = BAT_PROTECTED / 4. Calibrate ADC_AVCC_MV to the measured MCU AVCC.
constexpr uint32_t ADC_AVCC_MV = 5000UL;
constexpr uint32_t DIVIDER_TOP_OHMS = 36000UL;
constexpr uint32_t DIVIDER_BOTTOM_OHMS = 12000UL;

// 3S Li-ion / LiPo sanity window. BQ76905 cell-level protection remains the
// primary protection and must be configured independently. These are only
// pack-total firmware plausibility limits, not a substitute for cell data.
constexpr uint32_t PACK_MIN_MV = 9000UL;
constexpr uint32_t PACK_MAX_MV = 12800UL;

constexpr uint16_t TRIGGER_DEBOUNCE_MS = 35;
constexpr uint16_t DRIVER_ENABLE_SETTLE_US = 25;
constexpr uint16_t POST_PULSE_LOCKOUT_MS = 500;
constexpr uint16_t STATUS_INTERVAL_MS = 1000;

// Direct port masks. PB0 = D8 (WELD_GATE_CMD), PB1 = D9 (WELD_DRIVER_EN).
constexpr uint8_t WELD_PORT_MASK = _BV(PB0) | _BV(PB1);

// -----------------------------------------------------------------------------
// STATE / FAULTS
// -----------------------------------------------------------------------------
enum FaultCode : uint8_t {
  FAULT_NONE = 0,
  FAULT_BMS_ALERT,
  FAULT_BMS_NOT_FOUND,
  FAULT_BUCK_NOT_GOOD,
  FAULT_PACK_UNDERVOLTAGE,
  FAULT_PACK_OVERVOLTAGE,
  FAULT_BMS_CONFIGURATION_UNVERIFIED,
  FAULT_WELDING_DISABLED,
  FAULT_PULSE_NOT_CONFIGURED
};

volatile bool pulseActive = false;
volatile bool pulseFinished = false;
volatile bool pulseAbortedByBms = false;
volatile bool bmsAlertSeen = false;

bool bq76905Present = false;
bool triggerRawLast = HIGH;
bool triggerStable = HIGH;
bool triggerArmed = false;
uint32_t triggerLastChangeMs = 0;
uint32_t lastBqProbeMs = 0;
uint32_t lastStatusMs = 0;
uint32_t lastPulseMs = 0;
uint32_t lastPackVoltageMv = 0;
FaultCode lastReportedFault = FAULT_NONE;

// -----------------------------------------------------------------------------
// OUTPUT SAFETY
// -----------------------------------------------------------------------------
inline void forceWeldOutputsOffFast() {
  // One port write clears both controls. Safe state is LOW / LOW.
  PORTB &= (uint8_t)~WELD_PORT_MASK;
  TCCR1B = 0;                 // Stop Timer1
  TIMSK1 &= (uint8_t)~_BV(OCIE1A);
  pulseActive = false;
}

void forceWeldOutputsOff() {
  noInterrupts();
  forceWeldOutputsOffFast();
  interrupts();
}

// INT1: BQ76905 ALERT is open-drain and pulls LOW when an alarm occurs.
void bmsAlertISR() {
  forceWeldOutputsOffFast();
  bmsAlertSeen = true;
  pulseAbortedByBms = true;
}

// Timer1 CTC compare interrupt ends the pulse independently of loop timing.
ISR(TIMER1_COMPA_vect) {
  PORTB &= (uint8_t)~WELD_PORT_MASK;
  TCCR1B = 0;
  TIMSK1 &= (uint8_t)~_BV(OCIE1A);
  pulseActive = false;
  pulseFinished = true;
}

// -----------------------------------------------------------------------------
// HARDWARE MONITORING
// -----------------------------------------------------------------------------
uint32_t readPackVoltageMv() {
  // Average 16 readings to reduce ADC noise. Do not sample during a weld pulse.
  uint32_t sum = 0;
  for (uint8_t i = 0; i < 16; ++i) {
    sum += (uint16_t)analogRead(PIN_BAT_VMON);
    delayMicroseconds(250);
  }

  const uint32_t adcAverage = (sum + 8UL) / 16UL;
  const uint32_t dividerNumerator = DIVIDER_TOP_OHMS + DIVIDER_BOTTOM_OHMS;
  const uint32_t dividerDenominator = DIVIDER_BOTTOM_OHMS;

  // Pack mV = ADC * AVCC * (Rtop + Rbottom) / (1023 * Rbottom)
  const uint64_t numerator = (uint64_t)adcAverage * ADC_AVCC_MV * dividerNumerator;
  const uint64_t denominator = 1023ULL * dividerDenominator;
  return (uint32_t)((numerator + denominator / 2ULL) / denominator);
}

bool probeBq76905() {
  Wire.beginTransmission(BQ76905_I2C_ADDRESS);
  return Wire.endTransmission() == 0;
}

FaultCode getLiveFault(uint32_t packMv) {
  if (bmsAlertSeen || digitalRead(PIN_BMS_ALERT) == LOW) {
    return FAULT_BMS_ALERT;
  }
  if (!bq76905Present) {
    return FAULT_BMS_NOT_FOUND;
  }
  if (digitalRead(PIN_BUCK_PGOOD) != HIGH) {
    return FAULT_BUCK_NOT_GOOD;
  }
  if (packMv < PACK_MIN_MV) {
    return FAULT_PACK_UNDERVOLTAGE;
  }
  if (packMv > PACK_MAX_MV) {
    return FAULT_PACK_OVERVOLTAGE;
  }
#if !BQ76905_PROTECTION_CONFIG_VERIFIED
  return FAULT_BMS_CONFIGURATION_UNVERIFIED;
#endif
#if !ENABLE_WELDING
  return FAULT_WELDING_DISABLED;
#endif
#if WELD_PULSE_US == 0UL
  return FAULT_PULSE_NOT_CONFIGURED;
#endif
  return FAULT_NONE;
}

const __FlashStringHelper *faultText(FaultCode fault) {
  switch (fault) {
    case FAULT_NONE: return F("NONE");
    case FAULT_BMS_ALERT: return F("BMS ALERT active (LOW)");
    case FAULT_BMS_NOT_FOUND: return F("BQ76905 not responding at I2C 0x08");
    case FAULT_BUCK_NOT_GOOD: return F("5V buck PGOOD is LOW");
    case FAULT_PACK_UNDERVOLTAGE: return F("3S pack below firmware minimum");
    case FAULT_PACK_OVERVOLTAGE: return F("3S pack above firmware maximum");
    case FAULT_BMS_CONFIGURATION_UNVERIFIED: return F("BQ76905 protection configuration not verified");
    case FAULT_WELDING_DISABLED: return F("diagnostic-only build: welding disabled");
    case FAULT_PULSE_NOT_CONFIGURED: return F("weld pulse duration not configured");
    default: return F("UNKNOWN");
  }
}

bool performPreflight(uint32_t &packMv, FaultCode &fault) {
  forceWeldOutputsOff();

  // Refresh BQ presence immediately before any possible activation.
  bq76905Present = probeBq76905();
  packMv = readPackVoltageMv();
  fault = getLiveFault(packMv);
  return fault == FAULT_NONE;
}

// -----------------------------------------------------------------------------
// SINGLE, HARDWARE-TIMED PULSE
// -----------------------------------------------------------------------------
#if ENABLE_WELDING
bool startWeldPulse() {
  uint32_t packMv = 0;
  FaultCode fault = FAULT_NONE;
  if (!performPreflight(packMv, fault)) {
    Serial.print(F("Weld refused: "));
    Serial.println(faultText(fault));
    return false;
  }

  // Keep the command input LOW while enabling the driver.
  noInterrupts();
  if (bmsAlertSeen || (PIND & _BV(PD3)) == 0) {
    forceWeldOutputsOffFast();
    interrupts();
    Serial.println(F("Weld refused: BMS ALERT asserted at start."));
    return false;
  }
  PORTB &= (uint8_t)~_BV(PB0);
  PORTB |= _BV(PB1);  // UCC27524 ENA/ENB: HIGH enables both channels.
  interrupts();

  delayMicroseconds(DRIVER_ENABLE_SETTLE_US);

  // Recheck the asynchronous BMS fault after enabling the gate driver.
  noInterrupts();
  if (bmsAlertSeen || (PIND & _BV(PD3)) == 0) {
    forceWeldOutputsOffFast();
    interrupts();
    Serial.println(F("Weld aborted before pulse: BMS ALERT."));
    return false;
  }

  // Timer1 CTC at 2 MHz: OCR1A = 2 * pulse_us - 1.
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;
  OCR1A = (uint16_t)(WELD_PULSE_US * 2UL - 1UL);
  TIFR1 = _BV(OCF1A);             // Clear any stale compare flag
  TIMSK1 |= _BV(OCIE1A);          // Enable one-shot end-of-pulse ISR

  pulseFinished = false;
  pulseAbortedByBms = false;
  pulseActive = true;
  PORTB |= _BV(PB0);              // Gate command goes HIGH
  TCCR1B = _BV(WGM12) | _BV(CS11); // CTC, prescaler 8 (0.5 us/tick)
  interrupts();

  lastPulseMs = millis();
  Serial.print(F("Weld pulse started; configured duration = "));
  Serial.print(WELD_PULSE_US);
  Serial.println(F(" us"));
  return true;
}
#endif

// -----------------------------------------------------------------------------
// SERIAL STATUS / OPTIONAL OLED
// -----------------------------------------------------------------------------
void printStatus() {
  lastPackVoltageMv = readPackVoltageMv();
  bq76905Present = probeBq76905();
  const FaultCode fault = getLiveFault(lastPackVoltageMv);

  Serial.println(F("--- SPOT WELDER STATUS ---"));
  Serial.print(F("Pack: "));
  Serial.print(lastPackVoltageMv / 1000.0f, 3);
  Serial.println(F(" V"));
  Serial.print(F("Buck PGOOD: "));
  Serial.println(digitalRead(PIN_BUCK_PGOOD) == HIGH ? F("GOOD") : F("LOW / FAULT"));
  Serial.print(F("BQ76905 I2C @ 0x08: "));
  Serial.println(bq76905Present ? F("ACK") : F("NO ACK"));
  Serial.print(F("BMS ALERT: "));
  Serial.println(digitalRead(PIN_BMS_ALERT) == LOW ? F("ACTIVE (LOW)") : F("inactive"));
  Serial.print(F("Trigger: "));
  Serial.println(digitalRead(PIN_TRIGGER) == LOW ? F("pressed") : F("released"));
  Serial.print(F("Weld outputs: "));
  Serial.println((PORTB & WELD_PORT_MASK) == 0 ? F("LOW / LOW") : F("CHECK OUTPUT STATE"));
  Serial.print(F("Build mode: "));
#if ENABLE_WELDING
  Serial.println(F("WELD MODE compiled in"));
#else
  Serial.println(F("DIAGNOSTIC ONLY - WELDING LOCKED"));
#endif
  Serial.print(F("Preflight: "));
  Serial.println(faultText(fault));
  Serial.println(F("--------------------------"));

#if USE_SSD1306_OLED
  if (oledReady) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println(F("SPOT WELDER"));
    display.print(F("Pack: "));
    display.print(lastPackVoltageMv / 1000.0f, 2);
    display.println(F(" V"));
    display.print(F("Buck: "));
    display.println(digitalRead(PIN_BUCK_PGOOD) ? F("OK") : F("FAULT"));
    display.print(F("BMS: "));
    display.println((bq76905Present && digitalRead(PIN_BMS_ALERT)) ? F("OK") : F("FAULT"));
    display.println(ENABLE_WELDING ? F("WELD BUILD") : F("LOCKED / TEST"));
    display.println(faultText(fault));
    display.display();
  }
#endif
}

void printHelp() {
  Serial.println(F("Commands: s = status, ? = help"));
  Serial.println(F("There is no serial command that can arm or fire the welder."));
}

// -----------------------------------------------------------------------------
// TRIGGER DEBOUNCE - requires release after boot and after every trigger event
// -----------------------------------------------------------------------------
void handleTriggerPress() {
  Serial.println(F("Trigger event detected."));

#if ENABLE_WELDING
  if (pulseActive) {
    Serial.println(F("Ignored: pulse already active."));
    return;
  }
  if ((uint32_t)(millis() - lastPulseMs) < POST_PULSE_LOCKOUT_MS && lastPulseMs != 0) {
    Serial.println(F("Ignored: post-pulse lockout."));
    return;
  }
  startWeldPulse();
#else
  Serial.println(F("No weld output: diagnostic-only firmware build."));
  printStatus();
#endif
}

void updateTrigger() {
  const uint32_t now = millis();
  const bool raw = digitalRead(PIN_TRIGGER);

  if (raw != triggerRawLast) {
    triggerRawLast = raw;
    triggerLastChangeMs = now;
  }

  if ((uint32_t)(now - triggerLastChangeMs) >= TRIGGER_DEBOUNCE_MS && raw != triggerStable) {
    triggerStable = raw;
    if (triggerStable == HIGH) {
      triggerArmed = true; // Only a released trigger arms the next edge.
    } else if (triggerArmed) {
      triggerArmed = false; // One event per press; no auto-repeat while held.
      handleTriggerPress();
    }
  }
}

// -----------------------------------------------------------------------------
// ARDUINO ENTRY POINTS
// -----------------------------------------------------------------------------
void setup() {
  // Disable a watchdog left enabled by a previous reset before initialisation.
  MCUSR &= (uint8_t)~_BV(WDRF);
  wdt_disable();

  // Establish LOW output latches before setting the pins to outputs.
  PORTB &= (uint8_t)~WELD_PORT_MASK;
  DDRB |= WELD_PORT_MASK;
  forceWeldOutputsOff();

  pinMode(PIN_TRIGGER, INPUT_PULLUP); // R2 is also a hardware pull-up.
  pinMode(PIN_BMS_ALERT, INPUT);      // BQ76905 ALERT has external pull-up R15.
  pinMode(PIN_BUCK_PGOOD, INPUT);     // PG is open drain with external pull-up.
  pinMode(PIN_BAT_VMON, INPUT);

  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println(F("Spot Welder firmware / ATmega328P-AU / 16 MHz"));
  Serial.println(F("Safe boot: weld command LOW, driver enable LOW."));

  Wire.begin();
  Wire.setClock(100000UL);
  Wire.setWireTimeout(25000UL, true);
  delay(50);
  bq76905Present = probeBq76905();
  lastBqProbeMs = millis();

  // ALERT is open-drain and active LOW according to the BQ76905 datasheet.
  attachInterrupt(digitalPinToInterrupt(PIN_BMS_ALERT), bmsAlertISR, FALLING);
  if (digitalRead(PIN_BMS_ALERT) == LOW) {
    bmsAlertSeen = true;
    forceWeldOutputsOff();
  }

#if USE_SSD1306_OLED
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS);
  if (!oledReady) {
    Serial.println(F("OLED not found; continuing with Serial status."));
  }
#endif

  // A held trigger at power-up must be released before it can create an event.
  triggerRawLast = digitalRead(PIN_TRIGGER);
  triggerStable = triggerRawLast;
  triggerArmed = false;
  triggerLastChangeMs = millis();

  lastPackVoltageMv = readPackVoltageMv();
  printHelp();
  printStatus();

  // Main loop is intentionally non-blocking; Timer1 ends any enabled pulse.
  wdt_enable(WDTO_500MS);
}

void loop() {
  wdt_reset();

  if (bmsAlertSeen || digitalRead(PIN_BMS_ALERT) == LOW) {
    forceWeldOutputsOff();
    bmsAlertSeen = true;
  }

  if (pulseFinished) {
    noInterrupts();
    pulseFinished = false;
    interrupts();
    Serial.println(F("Pulse complete. Both outputs forced LOW."));
  }

  if (pulseAbortedByBms) {
    noInterrupts();
    pulseAbortedByBms = false;
    interrupts();
    Serial.println(F("Pulse aborted by BMS ALERT. Outputs forced LOW."));
  }

  // Retry detection at a slow rate so power-up sequencing can settle.
  if ((uint32_t)(millis() - lastBqProbeMs) >= 1000UL) {
    bq76905Present = probeBq76905();
    lastBqProbeMs = millis();
  }

  updateTrigger();

  // USB/UART commands are read-only diagnostics.
  while (Serial.available() > 0) {
    const char command = (char)Serial.read();
    if (command == 's' || command == 'S') {
      printStatus();
    } else if (command == '?' || command == 'h' || command == 'H') {
      printHelp();
    }
  }

  delay(2);
}
