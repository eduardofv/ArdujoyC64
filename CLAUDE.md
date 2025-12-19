# ArdujoyC64 - Project Context for Claude

## Project Overview
This is a hardware interface project that converts **modern analog joystick input TO classic Commodore 64 and Atari systems** via a DB9 port. Unlike most Arduino joystick adapter projects (which convert vintage joysticks to USB for modern computers), this project goes the opposite direction - allowing modern analog joysticks to work with vintage computers.

## Architecture

### Hardware Components
- **Analog Joystick Module**: Standard 2-axis analog joystick with fire button
- **Microcontroller**: ATtiny84 or Arduino (ATmega328P)
- **DB9 Connector**: Standard Atari/C64 joystick port connector

### Power Requirements
- **ATtiny84**: Consumes less than 100mA and can be powered directly from the C64 joystick port (DB9 pin 7: +5V, pin 8: GND)
- **ATmega328P (Arduino)**: Requires external power supply due to higher current consumption

### Software Design
The firmware reads analog values from the joystick and converts them to digital signals:
- **Threshold-based conversion**: HIGH_THRESHOLD (900) and LOW_THRESHOLD (200) determine when directions are active
- **Pin control**: Uses pinMode switching between OUTPUT (active, pulls to ground) and INPUT (inactive, high-impedance)
  - **CRITICAL**: Direction pins must be set to INPUT mode (not HIGH) to achieve true high-impedance state
  - Setting a pin to OUTPUT HIGH would still source current, which is incorrect for this interface
- **Proper C64/Atari interface**: The target systems have pull-up resistors and expect pins to be grounded when active

### Pin Mappings

#### ATtiny84
- Analog inputs: PA1 (X), PA2 (Y), PA3 (Fire)
- Digital outputs: PB0 (UP), PB1 (DOWN), PB2 (RIGHT), PB3 (LEFT), PA7 (FIRE)

#### ATmega328P (Arduino)
- Analog inputs: A0 (X), A1 (Y), A2 (Fire)
- Digital outputs: 13 (UP), 12 (DOWN), 10 (RIGHT), 11 (LEFT), 9 (FIRE)

## Project Structure
```
ArdujoyC64/
├── ArdujoyC64.ino          # Main Arduino firmware
├── Ardujoy_HW/             # KiCAD hardware design files
│   ├── Ardujoy_HW.kicad_pro
│   ├── Ardujoy_HW.kicad_sch
│   └── Ardujoy_HW.kicad_pcb
└── 3D/                     # Enclosure designs (Blender files and STLs)
```

## Current Status
- Firmware supports both ATtiny84 and ATmega328P
- Directional inputs working
- Fire button implementation commented out (line 87 in ArdujoyC64.ino)
- Hardware design completed in KiCAD
- 3D enclosure designs available

## Key Implementation Details
- The `set_joystick()` function handles the analog-to-digital conversion
- Serial debugging output available when using ATmega328P
- Thresholds may need calibration based on specific joystick module characteristics

## Potential Improvements
- Enable and test fire button functionality
- Add deadzone handling for center position
- Add calibration routine
- Implement EEPROM storage for threshold values
