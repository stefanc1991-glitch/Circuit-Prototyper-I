# Circuit Prototyper I: system design

Draft, 27 December 2026. The hub supplies, measures, analyzes and tests a prototype, with built-in functions and with external devices connected by cable. This draft is based on the [first version spec](spec.md).

## Block diagram

![Block diagram: external devices and the development PC connect to the hub, whose built-in functions and connection hub serve the prototype and attachable devices](block-diagram.png)

The device groups come from Stefan's overview of 27 December 2026. How the blocks connect, the guards and the ESP32's role as link to the PC are proposals. The line on the left shows a signal that the hub only passes through. The 24 V supply stays outside the hub, so no mains voltage enters it.

## Ports

External devices stay plugged in on one side of the circuit board. Cables on the other side run to the prototype or to attachable devices.

| Path | Device side | Connection hub side |
| --- | --- | --- |
| Digital signal analyzer, connected to the PC over USB | 8-channel pin header | Digital port: 8 channels and ground |
| Oscilloscope | 2 BNC sockets | 2 measuring points, each with ground |
| Fluke 45 | Banana sockets | Voltage measuring point, or in line with the power output |
| Function generator | BNC socket | Signal port with ground |
| Load simulation, at most 2 A | Banana sockets | Load port with ground |
| 24 V, 5 A power supply | Power input | Power output: 24–35 V, 1–20 V, 3.3 V and 5 V |
| Development PC | USB to the internal ESP32 | None, the PC controls and logs through the ESP32 |
| Type K thermocouple | None, the ESP32-S3 reads it | Screw terminals of the MAX6675 module |
| Peltier module | None, the ESP32-S3 controls it | Screw terminals for the 12 V supply and the module |

The connector types and channel counts are proposals.

## Built-in functions

Stefan named the functions. How to build them is a proposal.

| Function | Proposal for the first version |
| --- | --- |
| Function generator | Square wave and PWM from the internal ESP32, through a protected 3.3 V or 5 V output |
| Digital signal analyzer | The internal ESP32 records slow digital signals. The external analyzer handles fast ones |
| Load simulation | An adjustable current through a MOSFET on a heatsink, with its own current and temperature limit |
| DC-DC power output | The converters for 24–35 V, 1–20 V, 3.3 V and 5 V, with fast short-circuit protection |
| Internal ESP32 | Links the PC to the hub, and controls the other functions |

Built-in and external versions share the same ports on the connection hub. A switch per port must make sure that two generators never drive one port at the same time.

## Attachable devices

The connection hub needs a few standard ports, so these devices can be swapped easily. The port types are proposals.

| Port | Devices | Supply |
| --- | --- | --- |
| SPI | ZJY 1.54" IPS display | 3.3 V, to be checked per module |
| I²C | 128 × 64 OLED and sensors, if they use I²C | 3.3 V |
| Digital | Button panel and LED test panel | 3.3 V |
| 5 V power | HW-373 charger for one lithium-ion cell | 5 V, 1 A |
| Motor | Small motors | Up to 24 V and 4 A |
| Board | ESP32 for tests | USB or 5 V |

The ESP32 for tests runs the code you are trying out. The internal ESP32 stays separate, so a mistake in test code cannot disturb the hub.

The development PC shares its ground with the hub over USB. An isolated USB link is a possible later improvement.

## Temperature measurement

A type K thermocouple connects to a MAX6675 module, which an ESP32-S3 N16R8 reads over SPI. The first use is the hot side of a Peltier module. The pin numbers are a proposal.

| MAX6675 module | ESP32-S3 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SCK | GPIO12 |
| SO | GPIO13 |
| CS | GPIO10 |

- **3.3 V only:** at 5 V the module would put 5 V on the data line, which is too high for the ESP32-S3.
- **Pins to avoid:** GPIO35, 36 and 37 are used inside the N16R8 by its [octal PSRAM](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html).
- **Data line pull-up:** a pull-up to 3.3 V on SO lets the software notice a missing module. The ESP32-S3's internal one can do this over short wires.
- **Reading speed:** at most one reading every 0.25 s, because each reading restarts a conversion of about 0.2 s.
- **Thermocouple wires:** they run to the module's terminals without ordinary copper wire in between, which would add an error. The module sits away from warm converters.
- **Range:** 0 °C and up, which is enough because only the hot side is measured.

## Peltier control

The ESP32-S3 compares the hot side's temperature with a target and sets the Peltier's power with PWM. The Peltier is a TEC1-12710 (12 V, 10 A). The parts and values here are proposals. The code is in [peltier_regeling](../firmware/peltier_regeling/peltier_regeling.ino), and [peltier_max6675](../firmware/peltier_max6675/peltier_max6675.ino) only measures, for a first test.

| Part | Choice |
| --- | --- |
| Supply | Separate 12 V supply with a fuse for testing. A dedicated one of at least 12 A comes later |
| Switch | N-channel MOSFET between the Peltier's negative wire and ground, with a heatsink if needed |
| Gate | Gate driver fed from 12 V, controlled by GPIO4. A 10 kΩ resistor from gate to source keeps it off during start-up |
| Cooling | Stefan's heatsink on the hot side, and 2 fans of 12 V, 120 mA for the warm and the cold air |
| Thermal switch | Normally closed, on the heatsink, in series with the Peltier only |

- **Peak current:** PWM lowers the average power, but each pulse still draws up to 10 A. The supply, fuse, wires and MOSFET must handle that. This is why the hub's assumed 5 A low-voltage output cannot power it.
- **Fans:** together they draw 0.24 A. They connect straight to the 12 V supply, not to the PWM output or behind the thermal switch, so they keep running when the Peltier is off.
- **Control loop:** a PI controller, a common loop that corrects for the present and the accumulated error, runs every 0.5 s. Its starting values need tuning on the real heatsink.
- **Efficiency:** plain PWM cools less efficiently than a smooth current. [Guidance for Peltier modules](https://forum.digikey.com/t/tem-application-considerations/13256) suggests at most 10% ripple, so a filter is a possible later improvement.
- **Ground:** the Peltier's current returns straight to its own supply. One connection joins that supply's ground to the hub's ground, so the 10 A does not disturb the temperature reading.
- **Hung software:** a watchdog restarts the ESP32-S3, and the Peltier then stays off.

## Internal ESP32

The internal ESP32 sits on the hub's own circuit board. This draft assumes the ESP32-S3 N16R8, because the Peltier code is written for it. Stefan's overview says "ESP32C", so the type is still open. It will probably also measure the voltage on active ports.

- An ESP32-S3 works at 3.3 V, so each measured port needs a voltage divider and protection before its signal reaches the ESP32-S3.
- It could also take over the panel meter's job of showing output voltage and current.
- The output protection keeps working without it, so a software fault cannot leave a short circuit powered.
- The first board can reserve connections for these functions, even if their software comes later.

## Choices still open

Decided: each external device gets its own fixed port, and cables are moved by hand in the first version. The first three choices below matter most now, because they decide what goes on the circuit board.

| Block | Choice | Proposal |
| --- | --- | --- |
| Built-in functions | Analyzer, function generator and load simulation both built in and external | Both, with simple built-in versions |
| Internal ESP32 | ESP32-S3 or a C-series chip | ESP32-S3 N16R8 |
| Peltier control | Part of the hub or separate | Keep it until Stefan decides |
| Built-in functions | Highest frequency, analyzer speed and load current | Not stated yet |
| Ports and signal guards | Models of the external devices | Not stated yet |
| Signal paths | Fastest signal the board must pass | At least 1 MHz |
| Internal ESP32 | Show output voltage and current | Yes, instead of a separate panel meter |
| Peltier control | Dedicated supply, after testing | 12 V, at least 12 A |
| Voltage converters | Step-up as a bought module or designed onto the board | Bought module for the prototype, own design later |
| Connection hub | Which connectors come first | Pin headers for signals and screw terminals for power |
| All | Budget | Not stated yet |

The hub joins all instrument grounds at the negative side of the supply. An oscilloscope's ground clip on any other point can short the circuit, because it is usually connected to mains earth.
