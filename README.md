# Spot Welder

This is my mini Spot Welder project!! The idea is to make a compact spot welder for connecting lithium-ion batteries, with the control electronics and the weld module on separate PCBs inside an enclosure.

![Spot welder enclosure](IMAGES/Home-View.png)

## What Is It?

The Spot Welder has a main PCB, a separate weld module and a case to bring everything together! The main board has the control and monitoring circuits, while the weld module carries the welding power side.

## PCB Layouts

I made two separate PCBs for this project! Here are the full layouts with the routing visible.

| Main PCB | Weld Module |
| :---: | :---: |
| ![Main PCB routing](IMAGES/Main-PCB-routing.png) | ![Weld module routing](IMAGES/Weld-module-routing.png) |
| Control and monitoring circuits | Welding power connections and switching parts |

Here are the 3D views of both boards too!!

| Main PCB | Weld Module |
| :---: | :---: |
| ![Main PCB render](IMAGES/Main-PCB-angled.png) | ![Weld module render](IMAGES/Weld-module-angled.png) |

## Schematics

The main schematic is split across several sheets. Here are two views from KiCad! The full design is in the [PCB folder](PCB/).

### Main schematic
![Main schematic](IMAGES/Main-schematic.png)

### Input power
![Input power schematic](IMAGES/Input-power-schematic.png)

## enclosure

I designed a case around the electronics to keep the project together. Here's the top view of the enclosure!

![Top view of the case](IMAGES/Top-View.png)

## Assembly

This is the planned assembly order for the design, not a verified build guide. The enclosure hardware, interconnects and firmware still need to be checked before building.

**1. PCBs:** Use the [Gerbers](GERBERS/) for the main PCB and weld module, then populate them using the [BOM](BOM.csv) and KiCad files in [PCB](PCB/). Check component orientation and solder joints against the layouts and schematics.

**2. Fit:** Dry-fit the boards and display in the enclosure using the views above. Check mounting, clearance and access to the connectors before securing the parts.

**3. Connections:** Refer to the KiCad schematics and connector labels for the board, display, power and welding connections. Verify pinouts, polarity, insulation and cable ratings rather than relying on the renders for wiring.

**4. Checks:** With power disconnected and capacitors discharged, inspect for solder bridges, shorts and wiring errors before applying power. The design and assembly need verification before use.

## Features

| Part of the design | What it's for |
| --- | --- |
| Main PCB | Control, input power and battery monitoring circuits |
| Weld module | MOSFET switching, capacitors and weld connections |
| Enclosure | A compact case for the electronics |

## Project Files and BOM

The [BOM](BOM.csv) has the component list for the project. The [PCB](PCB/) folder has the KiCad design files and [GERBERS](GERBERS/) has the board fabrication files.

The [CAD](CAD/) folder has the board STEP models, and [IMAGES](IMAGES/) has the renders and exports used here.