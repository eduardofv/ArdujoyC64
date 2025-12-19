# ArdujoyC64

## Modern Analog Joystick → Commodore 64/Atari Adapter

**Convert modern analog joysticks TO work with vintage C64 and Atari systems**

## Overview

ArdujoyC64 is a hardware interface that allows you to use **modern analog joystick modules with classic Commodore 64 and Atari computers**. The adapter reads analog input from a standard joystick module and converts it to the digital format expected by the DB9 joystick port.

Unlike most Arduino joystick adapters (which convert vintage joysticks to USB), this project goes **from modern TO vintage** - bringing modern analog control to classic 8-bit computers.

## What Makes This Project Unique

Most Arduino joystick adapter projects convert **vintage → modern** (retro joysticks to USB). This project does the opposite: **modern → vintage**, allowing you to use inexpensive, readily-available analog joystick modules with your classic Commodore 64 or Atari computer.

## Features

- **Direction**: Modern analog joystick → C64/Atari (not the typical vintage → USB direction)
- Compatible with ATtiny84 and Arduino (ATmega328P) microcontrollers
- Reads 2-axis analog joystick input (X, Y axes)
- Reads analog fire button input
- Converts all analog signals to digital outputs for DB9 port (5 directions + fire)
- Proper high-impedance interface for C64/Atari systems
- Adjustable sensitivity thresholds
- Serial debugging support (ATmega328P only)
- ATtiny84 version can be powered directly from the C64 port

## Hardware Requirements

- ATtiny84 or Arduino board (ATmega328P)
- Standard analog joystick module (2-axis with fire button)
- DB9 male connector
- PCB or breadboard for connections

## Power Supply

- **ATtiny84**: Consumes less than 100mA and can be powered directly from the C64/Atari joystick port via DB9 pins 7 (+5V) and 8 (GND). No external power supply needed.
- **ATmega328P (Arduino)**: Requires external power supply (via USB or separate 5V adapter) due to higher current consumption.

## Pin Connections

### ATtiny84
| Function | Pin |
|----------|-----|
| Analog X | PA1 |
| Analog Y | PA2 |
| Analog Fire | PA3 |
| Joy UP | PB0 |
| Joy DOWN | PB1 |
| Joy LEFT | PB3 |
| Joy RIGHT | PB2 |
| Joy FIRE | PA7 |

### ATmega328P (Arduino)
| Function | Pin |
|----------|-----|
| Analog X | A0 |
| Analog Y | A1 |
| Analog Fire | A2 |
| Joy UP | 13 |
| Joy DOWN | 12 |
| Joy LEFT | 11 |
| Joy RIGHT | 10 |
| Joy FIRE | 9 |

### DB9 Joystick Port (Target)
| Pin | Function |
|-----|----------|
| 1 | UP |
| 2 | DOWN |
| 3 | LEFT |
| 4 | RIGHT |
| 5 | POT Y (not used) |
| 6 | FIRE |
| 7 | +5V |
| 8 | GND |
| 9 | POT X (not used) |

## Software

### Building and Uploading

1. Open `ArdujoyC64.ino` in Arduino IDE
2. Select your board (ATtiny84 or Arduino Uno)
3. Select the appropriate port
4. Upload the sketch

For ATtiny84, you'll need to install the ATtiny board support:
- Add `http://drazzy.com/package_drazzy.com_index.json` to Additional Board Manager URLs
- Install "ATTinyCore" from Board Manager

### Configuration

The firmware includes adjustable thresholds for joystick sensitivity:

```cpp
#define HIGH_THRESHOLD 900  // Upper threshold for analog reading
#define LOW_THRESHOLD 200   // Lower threshold for analog reading
```

Adjust these values based on your specific joystick module's characteristics.

## Hardware Design

The `Ardujoy_HW/` directory contains KiCAD project files for a custom PCB design:
- Schematic (`.kicad_sch`)
- PCB layout (`.kicad_pcb`)
- Project files (`.kicad_pro`)

## Enclosure

The `3D/` directory contains Blender files and STL files for 3D-printable enclosures.

## How It Works

The adapter reads analog values from the joystick (0-1023) and compares them against configurable thresholds:
- **UP**: Y value < 900
- **DOWN**: Y value > 200
- **LEFT**: X value > 200
- **RIGHT**: X value < 900

When a direction is active, the corresponding output pin is set to OUTPUT mode and pulled LOW (ground). When inactive, the pin is set to INPUT mode (high-impedance), allowing the C64/Atari's internal pull-up resistors to pull the line HIGH.

### Important Technical Note

The direction pins **must be set to INPUT mode** (not OUTPUT HIGH) to achieve true high-impedance state when inactive. Setting a pin to OUTPUT HIGH would source current to the C64/Atari port, which is incorrect and could damage the system. The INPUT mode creates a high-impedance state, allowing the computer's internal pull-up resistors to control the line voltage.

## Known Issues / TODO

- Consider adding deadzone handling for center position
- Add calibration routine
- EEPROM storage for custom threshold values
- Test fire button threshold sensitivity and adjust if needed

## References

### ATtiny84 Programming
- [Writing Sketches for ATtiny84](https://forum.arduino.cc/t/writing-sketches-for-attiny84/1274001) - Arduino Forum guide
- [Programming ATtiny84](https://www.hackster.io/Arnov_Sharma_makes/programming-attiny84-088482) - Hackster.io tutorial

### Commodore 64 Joystick Port
- [Control Port - C64-Wiki](https://www.c64-wiki.com/wiki/Control_Port) - Complete technical specifications for the C64 joystick/control port pinout and protocol

## License

Created by eduardofv

## Repository

ArdujoyC64 - Bring modern analog joysticks to your C64 and Atari. Arduino/ATtiny adapter with KiCAD schematics and 3D-printable enclosure.

## Contributing

Feel free to submit issues and pull requests.
