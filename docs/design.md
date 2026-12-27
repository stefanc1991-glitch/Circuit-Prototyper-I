# Circuit Prototyper I: system design

Draft, 27 December 2026. The hub powers the circuit and connects it to separate bench instruments, which do the measuring. The hub itself measures only temperature, with an ESP32-S3. This draft is based on the [first version spec](spec.md).

## Block diagram

![Block diagram: power and instruments run through the hub to the prototype, and an ESP32-S3 reads the temperature](block-diagram.png)

The supply, the converters, the four instruments, the temperature measurement, the pass-through connections and the ports for cables to the prototype come from Stefan. The signal guards, panel meter and all other numbers are proposals. The Mean Well supply stays outside the hub, so no mains voltage enters it.

## Ports

Instruments stay plugged in on one side of the circuit board. Cables on the other side run to the prototype board or product.

| Path | Instrument side | Prototype side |
| --- | --- | --- |
| PC, then USB digital analyzer | 8-channel pin header | Digital port: 8 channels and ground |
| Oscilloscope | 2 BNC sockets | 2 measuring points, each with ground |
| Fluke 45 | Banana sockets | Voltage measuring point, or in line with the power output |
| Signal generator | BNC socket | Signal port with ground |
| Type K thermocouple | None, the ESP32-S3 reads it | Screw terminals of the MAX6675 module |
| Mean Well supply | Power input | Power output: 24–35 V, 1–20 V, 3.3 V and 5 V |

The connector types and channel counts are proposals.

## Temperature measurement

A type K thermocouple connects to a MAX6675 module, which an ESP32-S3 N16R8 reads over SPI. The first use is the temperature of a Peltier module. The pin numbers are a proposal.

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
- **Range:** 0 °C and up. Colder than that needs another module, such as one with a MAX31855.

## Other ESP32-S3 functions

Stefan will probably add more functions, such as measuring the voltage on active ports. This draft assumes the ESP32-S3 sits on the hub's own circuit board.

- An ESP32-S3 works at 3.3 V, so each measured port needs a voltage divider and protection before its signal reaches the ESP32-S3.
- It could also take over the panel meter's job of showing output voltage and current.
- The output protection keeps working without it, so a software fault cannot leave a short circuit powered.
- The first board can reserve connections for these functions, even if their software comes later.

## Choices still open

Decided: each instrument gets its own fixed port, and cables are moved by hand in the first version. The instrument models matter most now, because they set the connectors and voltage limits.

| Block | Choice | Proposal |
| --- | --- | --- |
| Instrument ports and signal guards | Oscilloscope, analyzer and generator models | Not stated yet |
| Signal paths | Fastest signal the board must pass | At least 1 MHz |
| ESP32-S3 | On the hub's board or outside it | On the board |
| ESP32-S3 | What it does besides temperature and port voltages | Show output voltage and current |
| Temperature | Whether the Peltier's cold side must be measured below 0 °C | Start with the MAX6675, from 0 °C |
| Voltage converters | Step-up as a bought module or designed onto the board | Bought module for the prototype, own design later |
| Prototype ports | Which connectors come first | Pin headers for signals and screw terminals for power |
| All | Budget | Not stated yet |

The hub joins all instrument grounds at the negative side of the supply. An oscilloscope's ground clip on any other point can short the circuit, because it is usually connected to mains earth.
