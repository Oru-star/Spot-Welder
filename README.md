# Spot Welder

A compact spot welder concept for joining lithium-ion battery cells. The design uses a control/monitoring PCB and a separate MOSFET weld module housed in a custom enclosure.

![Spot welder enclosure](IMAGES/Home-View.png)

## Boards

| | Main PCB | Weld module |
| --- | --- | --- |
| Routing | ![Main PCB routing](IMAGES/Main-PCB-routing.png) | ![Weld module routing](IMAGES/Weld-module-routing.png) |
| 3D view | ![Main PCB render](IMAGES/Main-PCB-angled.png) | ![Weld module render](IMAGES/Weld-module-angled.png) |
| Role | Control, input power and monitoring | MOSFET switching and welding connections |

## Schematics and enclosure

The full KiCad design is in [PCB/](PCB/).

![Main schematic](IMAGES/Main-schematic.png)

![Input power schematic](IMAGES/Input-power-schematic.png)

![Enclosure top view](IMAGES/Top-View.png)

## Assembly notes

This is a planned assembly sequence, not a verified build guide. Fabricate both boards from [GERBERS/](GERBERS/), test their fit in the printed enclosure, then assemble and wire from the schematics. Before applying power, disconnect the battery, discharge capacitors, and check polarity, pinouts, solder bridges, shorts and cable routing. Verify the enclosure hardware, interconnects and firmware before use.

## Complete bill of materials

The full BOM is included below and in [BOM.csv](BOM.csv). Each of the 99 populated component references is listed separately with its footprint, suggested MPN/LCSC code, unit price and direct product link. Quantities are one per reference. PCB-only copper features are listed separately and are not purchasable parts.

### Main controller / power PCB (69 parts)

| Ref. | Part / value | KiCad footprint | Suggested MPN / LCSC | Unit price (USD) | Link |
| --- | --- | --- | --- | ---: | --- |
| `C1` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C2` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C3` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C4` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C5` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C6` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C9` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C11` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C12` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C13` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C16` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C21` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C7` | 22pF | `C_0603_1608Metric` | TCC0603COG220J500CT / C376775 | $0.0048 | [LCSC](https://www.lcsc.com/product-detail/C376775.html) |
| `C8` | 22pF | `C_0603_1608Metric` | TCC0603COG220J500CT / C376775 | $0.0048 | [LCSC](https://www.lcsc.com/product-detail/C376775.html) |
| `C10` | 220uF | `CP_Radial_D10.0mm_P5.00mm` | 25NXA220MEFC10X12.5 | $0.7500 | [DigiKey](https://www.digikey.in/en/products/detail/rubycon/25NXA220MEFC10X12-5/3563550) |
| `C14` | 4.7uF | `C_1206_3216Metric` | 1206B475K500CT / C105199 | $0.1591 | [LCSC](https://www.lcsc.com/product-detail/C105199.html) |
| `C18` | 4.7uF | `C_1206_3216Metric` | 1206B475K500CT / C105199 | $0.1591 | [LCSC](https://www.lcsc.com/product-detail/C105199.html) |
| `C15` | 220nF | `C_0603_1608Metric` | CS0603KRX7R9BB224 / C1882480 | $0.0321 | [LCSC](https://www.lcsc.com/product-detail/C1882480.html) |
| `C17` | 1uF | `C_0603_1608Metric` | CC0603KRX7R8BB105 / C106858 | $0.0183 | [LCSC](https://www.lcsc.com/product-detail/C106858.html) |
| `C22` | 1uF | `C_0603_1608Metric` | CC0603KRX7R8BB105 / C106858 | $0.0183 | [LCSC](https://www.lcsc.com/product-detail/C106858.html) |
| `C23` | 1uF | `C_0603_1608Metric` | CC0603KRX7R8BB105 / C106858 | $0.0183 | [LCSC](https://www.lcsc.com/product-detail/C106858.html) |
| `C24` | 1uF | `C_0603_1608Metric` | CC0603KRX7R8BB105 / C106858 | $0.0183 | [LCSC](https://www.lcsc.com/product-detail/C106858.html) |
| `C25` | 1uF | `C_0603_1608Metric` | CC0603KRX7R8BB105 / C106858 | $0.0183 | [LCSC](https://www.lcsc.com/product-detail/C106858.html) |
| `C26` | 1uF | `C_0603_1608Metric` | CC0603KRX7R8BB105 / C106858 | $0.0183 | [LCSC](https://www.lcsc.com/product-detail/C106858.html) |
| `C19` | 22uF | `C_1210_3225Metric` | CC1210KKX7R8BB226 / C5341638 | $0.5304 | [LCSC](https://www.lcsc.com/product-detail/C5341638.html) |
| `C20` | 22uF | `C_1210_3225Metric` | CC1210KKX7R8BB226 / C5341638 | $0.5304 | [LCSC](https://www.lcsc.com/product-detail/C5341638.html) |
| `C27` | 1nF | `C_0603_1608Metric` | TCC0603X7R102J500CT / C5360811 | $0.0052 | [LCSC](https://www.lcsc.com/product-detail/Multilayer-Ceramic-Capacitors-MLCC-SMD-SMT_CCTC-TCC0603X7R102J500CT_C5360811.html) |
| `C28` | 100pF | `C_0603_1608Metric` | C0603C101F5GACTU / C2167591 | $0.1684 | [LCSC](https://www.lcsc.com/product-detail/C2167591.html) |
| `C29` | 2.2uF | `C_0805_2012Metric` | CC0805KKX7R7BB225 / C107128 | $0.0601 | [LCSC](https://www.lcsc.com/product-detail/C107128.html) |
| `C30` | 2.2uF | `C_0805_2012Metric` | CC0805KKX7R7BB225 / C107128 | $0.0601 | [LCSC](https://www.lcsc.com/product-detail/C107128.html) |
| `D1` | SMBJ15CA | `D_SMB` | SMBJ15CA / C160799 | $0.0574 | [LCSC](https://www.lcsc.com/product-detail/_SMBJ15CA_C160799.html) |
| `D2` | 1N4148W | `D_SOD-123` | 1N4148W / C466653 | $0.0079 | [LCSC](https://www.lcsc.com/product-detail/Switching-Diodes_High-Diode-1N4148W_C466653.html) |
| `F1` | Mini-blade PCB fuse holder (fuse insert not specified) | `Fuseholder_Blade_Mini_Keystone_3568` | 3568 | $1.2053 | [element14](https://in.element14.com/keystone/3568/fuse-holder-0-8-x-2-8mm-pcb-mount/dp/2504685) |
| `F2` | 6 mm² solder-wire connection (CAD label: 100A; not a rated connector) | `SolderWire-6sqmm_1x02_P14mm_D3.5mm_OD7mm` | 4520054 H07V-K 1 × 6 mm² | $2.5700 | [TME](https://www.tme.com/in/en/details/h07v-k1x6.0wh/single-core-cable-strand/lapp/4520054/) |
| `J1` | Conn_01x06 | `PinHeader_1x06_P2.54mm_Vertical` | PH1-06-UA | $0.1000 | [DigiKey](https://www.digikey.com/en/products/detail/adam-tech/PH1-06-UA/9830394) |
| `J2` | Conn_02x03_Odd_Even | `PinHeader_2x03_P2.54mm_Vertical` | TSW-103-07-G-D | $0.5800 | [DigiKey](https://www.digikey.in/en/products/detail/samtec-inc/TSW-103-07-G-D/1101274) |
| `J3` | Conn_01x02 | `PinHeader_1x02_P2.54mm_Vertical` | 1010301071 | $0.0536 | [LCSC](https://www.lcsc.com/product-detail/C51898250.html) |
| `J4` | 3S_LIPO_INPUT | `AMASS_XT90PW-M_1x02_P10.90mm_Horizontal` | XT90PW-M | $1.7300 | [TME](https://www.tme.eu/en/details/xt90pw-m/dc-power-connectors/amass/) |
| `J5` | Conn_01x06 | `JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical` | B6B-XH-A(LF)(SN) / C144397 | $0.1309 | [Varnitronics](https://varnitronics.com/components/p/b6b-xh-a-lf-sn-C144397) |
| `J8` | 3S_BALANCE_SENSE | `JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical` | B4B-XH-A(LF)(SN) / C144395 | $0.0614 | [LCSC](https://www.lcsc.com/product-detail/C144395.html) |
| `J9` | BATTERY_NTC | `JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical` | B2B-XH-A(LF)(SN) / C158012 | $0.0577 | [Varnitronics](https://www.varnitronics.com/components/p/b2b-xh-a-lf-sn-C158012) |
| `J10` | Conn_01x04 | `PinHeader_1x04_P2.54mm_Vertical` | PH2.54-01-04PZD | $0.0340 | [LCSC](https://www.lcsc.com/product-detail/C7501582.html) |
| `L1` | 10uH | `L_Vishay_IHLP-2525` | IHLP2525CZEK100M5A | $0.6360 | [DigiKey](https://www.digikey.in/en/products/detail/vishay-dale/IHLP2525CZEK100M5A/26235978) |
| `Q1` | HSU8048 | `TO-252-2` | HSU8048 / C845608 | $0.5569 | [LCSC](https://item.szlcsc.com/905909.html) |
| `R1` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R2` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R15` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R23` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R3` | 100K | `R_0603_1608Metric` | RC0603FR-07100KL / C14675 | $0.0047 | [LCSC](https://www.lcsc.com/product-detail/C14675.html) |
| `R4` | 100K | `R_0603_1608Metric` | RC0603FR-07100KL / C14675 | $0.0047 | [LCSC](https://www.lcsc.com/product-detail/C14675.html) |
| `R5` | 24.9K | `R_0603_1608Metric` | RC0603FR-0724K9L | $0.1000 | [DigiKey](https://www.digikey.in/en/products/detail/yageo/RC0603FR-0724K9L/727080) |
| `R6` | 36K | `R_0603_1608Metric` | RC0603FR-0736KL | $0.1100 | [DigiKey](https://www.digikey.in/en/products/detail/yageo/RC0603FR-0736KL/727179) |
| `R7` | 12K | `R_0603_1608Metric` | RC0603FR-0712KL / C114659 | $0.0039 | [LCSC](https://www.lcsc.com/product-detail/C114659.html) |
| `R8` | 47ohm | `R_0603_1608Metric` | RC0603FR-0747RL / C114623 | $0.0046 | [LCSC](https://www.lcsc.com/product-detail/C114623.html) |
| `R9` | 47ohm | `R_0603_1608Metric` | RC0603FR-0747RL / C114623 | $0.0046 | [LCSC](https://www.lcsc.com/product-detail/C114623.html) |
| `R10` | 47ohm | `R_0603_1608Metric` | RC0603FR-0747RL / C114623 | $0.0046 | [LCSC](https://www.lcsc.com/product-detail/C114623.html) |
| `R11` | 47ohm | `R_0603_1608Metric` | RC0603FR-0747RL / C114623 | $0.0046 | [LCSC](https://www.lcsc.com/product-detail/C114623.html) |
| `R12` | 100ohm | `R_0603_1608Metric` | RC0603FR-07100RL / C105588 | $0.0034 | [LCSC](https://www.lcsc.com/product-detail/C105588.html) |
| `R13` | 4.7K | `R_0603_1608Metric` | RC0603FR-074K7L / C99782 | $0.0032 | [LCSC](https://www.lcsc.com/product-detail/C99782.html) |
| `R14` | 4.7K | `R_0603_1608Metric` | RC0603FR-074K7L / C99782 | $0.0032 | [LCSC](https://www.lcsc.com/product-detail/C99782.html) |
| `R16` | 200K | `R_0603_1608Metric` | RC0603FR-07200KL | $0.0135 | [element14](https://in.element14.com/yageo/rc0603fr-07200kl/res-200k-1-0-1w-0603-thick-film/dp/3495762) |
| `TH1` | 10KNTC | `R_0603_1608Metric` | NTCS0603E3103FLT / C142556 | $0.3448 | [LCSC](https://www.lcsc.com/product-detail/C142556.html) |
| `U1` | ATmega328P-A | `TQFP-32_7x7mm_P0.8mm` | ATMEGA328P-AU / C14877 | $2.4894 | [LCSC](https://www.lcsc.com/product-detail/C14877.html) |
| `U2` | LM74700QDBVRQ1 | `C2941042_SOT-23-6_L2_9-W1_6-P0_95-LS2_8-BL` | LM74700QDBVRQ1 / C2941042 | $2.1727 | [LCSC](https://www.lcsc.com/product-detail/C2941042.html) |
| `U3` | LMR36520FADDAR | `C1858395_POWERPAD-SO-8_L4_9-W3_9-P1_27-LS6_0-BL-EP` | LMR36520FADDAR / C1858395 | $0.6868* | [LCSC](https://www.lcsc.com/product-detail/C1858395.html) |
| `U4` | BQ76905RGRR | `C22394458_VQFN-20_L3_5-W3_5-P0_50-TL-EP2_1` | BQ76905RGRR / C22394458 | $5.9903 | [LCSC](https://www.lcsc.com/product-detail/C22394458.html) |
| `U5` | PCA9306 | `SOIC-8_3.9x4.9mm_P1.27mm` | PCA9306D,118 | $1.0794 | [DigiKey](https://www.digikey.in/en/products/detail/nxp-usa-inc/PCA9306D-118/1300968) |
| `U6` | TLV75533PDBVR | `C404027_SOT-23-5_L3_0-W1_7-P0_95-LS2_8-BR` | TLV75533PDBVR / C404027 | $0.1230 | [LCSC](https://www.lcsc.com/product-detail/C404027.html) |
| `Y1` | 16MHz | `Crystal_SMD_5032-2Pin_5.0x3.2mm` | ABM3-16.000MHZ-B2-T | $0.1900 | [Product page](https://us.rs-online.com/product/abracon/abm3-16-000mhz-b2-t/73885161/) |

### MOSFET weld-module PCB (30 parts)

| Ref. | Part / value | KiCad footprint | Suggested MPN / LCSC | Unit price (USD) | Link |
| --- | --- | --- | --- | ---: | --- |
| `C1` | 470uF | `CP_Radial_D10.0mm_P5.00mm` | 860160375025 | $0.5300 | [DigiKey](https://www.digikey.com/en/products/detail/w%C3%BCrth-elektronik/860160375025/5727708) |
| `C2` | 10uF | `C_1210_3225Metric` | 1210B106K250NT / C105471 | $0.3966 | [LCSC](https://www.lcsc.com/product-detail/C105471.html) |
| `C3` | 100nF | `C_0603_1608Metric` | C0603B104J500NT / C17702748 | $0.0120 | [LCSC](https://www.lcsc.com/product-detail/C17702748.html) |
| `C5` | 2200µF | `CP_Radial_D16.0mm_P7.50mm` | ESRG160ELL222ML15S | $0.5700 | [Product page](https://www.chemi-con.co.jp/en/products/detail-condenser.php?part_number=ESRG160ELL222ML15S) |
| `C6` | 2200µF | `CP_Radial_D16.0mm_P7.50mm` | ESRG160ELL222ML15S | $0.5700 | [Product page](https://www.chemi-con.co.jp/en/products/detail-condenser.php?part_number=ESRG160ELL222ML15S) |
| `D1` | SS34 | `D_SMA` | SS34 / C8678 | $0.0351 | [LCSC](https://www.lcsc.com/product-detail/C8678.html) |
| `D2` | 1N4148W | `D_SOD-123` | 1N4148W / C466653 | $0.0079 | [LCSC](https://www.lcsc.com/product-detail/Switching-Diodes_High-Diode-1N4148W_C466653.html) |
| `D3` | 5.0SMDJ18A | `D_SMC` | 5.0SMDJ18A / C41428776 | $0.3623 | [LCSC](https://www.lcsc.com/product-detail/C41428776.html) |
| `D4` | VS-100BGQ045-N4 | `TO-218-2_Vertical` | VS-100BGQ045-N4 | $4.4903 | [Product page](https://www.vishay.com/en/product/97223/) |
| `D5` | VS-100BGQ045-N4 | `TO-218-2_Vertical` | VS-100BGQ045-N4 | $4.4903 | [Product page](https://www.vishay.com/en/product/97223/) |
| `D6` | VS-100BGQ045-N4 | `TO-218-2_Vertical` | VS-100BGQ045-N4 | $4.4903 | [Product page](https://www.vishay.com/en/product/97223/) |
| `J1` | Conn_01x06 | `JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical` | B6B-XH-A(LF)(SN) / C144397 | $0.1309 | [Varnitronics](https://varnitronics.com/components/p/b6b-xh-a-lf-sn-C144397) |
| `Q1` | IPT009N06NM5 | `Infineon_PG-HSOF-8-1` | IPT009N06NM5ATMA1 | $6.4000 | [DigiKey](https://www.digikey.com/en/products/detail/infineon-technologies/IPT009N06NM5ATMA1/21274907) |
| `Q2` | IPT009N06NM5 | `Infineon_PG-HSOF-8-1` | IPT009N06NM5ATMA1 | $6.4000 | [DigiKey](https://www.digikey.com/en/products/detail/infineon-technologies/IPT009N06NM5ATMA1/21274907) |
| `Q3` | IPT009N06NM5 | `Infineon_PG-HSOF-8-1` | IPT009N06NM5ATMA1 | $6.4000 | [DigiKey](https://www.digikey.com/en/products/detail/infineon-technologies/IPT009N06NM5ATMA1/21274907) |
| `Q4` | IPT009N06NM5 | `Infineon_PG-HSOF-8-1` | IPT009N06NM5ATMA1 | $6.4000 | [DigiKey](https://www.digikey.com/en/products/detail/infineon-technologies/IPT009N06NM5ATMA1/21274907) |
| `R1` | 10R | `R_0603_1608Metric` | RC0603FR-7W10RL / C859111 | $0.0303 | [element14](https://in.element14.com/yageo/rc0603fr-7w10rl/res-10r-1-0-2w-thick-film-0603/dp/4149453) |
| `R2` | 10R | `R_Axial_DIN0617_L17.0mm_D6.0mm_P20.32mm_Horizontal` | MCF-2W-10R | $0.1718 | [element14](https://in.element14.com/multicomp-pro/mcf-2w-10r/res-10r-5-2w-axial-carbon-film/dp/9338039) |
| `R3` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R4` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R7` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R9` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R11` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R13` | 10K | `R_0603_1608Metric` | RC0603FR-0710KL / C98220 | $0.0050 | [LCSC](https://www.lcsc.com/product-detail/C98220.html) |
| `R5` | 1K | `R_0603_1608Metric` | RC0603FR-071KL / C22548 | $0.0039 | [LCSC](https://www.lcsc.com/product-detail/C22548.html) |
| `R6` | 4.7R | `R_1206_3216Metric` | RC1206FR-7W4R7L / C859161 | $0.2139 | [DigiKey](https://www.digikey.in/en/products/detail/yageo/RC1206FR-7W4R7L/12698835) |
| `R8` | 4.7R | `R_1206_3216Metric` | RC1206FR-7W4R7L / C859161 | $0.2139 | [DigiKey](https://www.digikey.in/en/products/detail/yageo/RC1206FR-7W4R7L/12698835) |
| `R10` | 4.7R | `R_1206_3216Metric` | RC1206FR-7W4R7L / C859161 | $0.2139 | [DigiKey](https://www.digikey.in/en/products/detail/yageo/RC1206FR-7W4R7L/12698835) |
| `R12` | 4.7R | `R_1206_3216Metric` | RC1206FR-7W4R7L / C859161 | $0.2139 | [DigiKey](https://www.digikey.in/en/products/detail/yageo/RC1206FR-7W4R7L/12698835) |
| `U1` | UCC27524D | `SOIC-8_3.9x4.9mm_P1.27mm` | UCC27524D | $2.1300 | [TME](https://www.tme.com/in/en/details/ucc27524d/mosfet-igbt-drivers/texas-instruments/) |

### PCB-only features (8)

| Ref. | Board | Feature | Footprint | Reference |
| --- | --- | --- | --- | --- |
| `NT1` | Main controller / power PCB | PCB net-tie copper feature (not a separately purchased component) | `NetTie-2_SMD_Pad0.5mm` | [KiCad](https://kicad.github.io/footprints/NetTie.html) |
| `F1` | MOSFET weld-module PCB | PCB mounting-hole pad labelled 100A (not a fuse or current rating) | `MountingHole_6.5mm_Pad` | [KiCad](https://kicad.github.io/footprints/MountingHole) |
| `TP1` | MOSFET weld-module PCB | PCB copper test pads (no discrete test-point part) | `TestPoint_Pad_D1.5mm` | [KiCad](https://kicad.github.io/footprints/TestPoint) |
| `TP2` | MOSFET weld-module PCB | PCB copper test pads (no discrete test-point part) | `TestPoint_Pad_D1.5mm` | [KiCad](https://kicad.github.io/footprints/TestPoint) |
| `TP3` | MOSFET weld-module PCB | PCB copper test pads (no discrete test-point part) | `TestPoint_Pad_D1.5mm` | [KiCad](https://kicad.github.io/footprints/TestPoint) |
| `TP4` | MOSFET weld-module PCB | PCB copper test pads (no discrete test-point part) | `TestPoint_Pad_D1.5mm` | [KiCad](https://kicad.github.io/footprints/TestPoint) |
| `TP5` | MOSFET weld-module PCB | PCB copper test pads (no discrete test-point part) | `TestPoint_Pad_D1.5mm` | [KiCad](https://kicad.github.io/footprints/TestPoint) |
| `TP6` | MOSFET weld-module PCB | PCB copper test pads (no discrete test-point part) | `TestPoint_Pad_D1.5mm` | [KiCad](https://kicad.github.io/footprints/TestPoint) |
### Project cost (USD)

| Cost item | Amount |
| --- | ---: |
| Main PCB components (69 parts) | $23.17 |
| Weld module components (30 parts) | $44.91 |
| **Components subtotal (99 parts)** | **$68.08** |
| Main PCB fabrication (5 pcs) | $8.00 |
| Weld module PCB fabrication (5 pcs) | $8.00 |
| PCB shipping estimates | $18.90 |
| 3D printing — **Printing Legion (FREE)** | **$0.00** |
| **PROJECT GRAND TOTAL** | **$102.98** |

## Project files

- [PCB/](PCB/) — KiCad design files
- [GERBERS/](GERBERS/) — fabrication files
- [CAD/](CAD/) — board STEP models and enclosure CAD
- [IMAGES/](IMAGES/) — renders and exports
- [BOM.csv](BOM.csv) — detailed spreadsheet BOM
