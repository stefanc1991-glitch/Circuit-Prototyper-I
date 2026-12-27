# Circuit Prototyper I: first version spec

Draft for correction, 27 December 2026. Items marked **Stated** come from Stefan. Items marked **Assumed** are proposals to confirm or change.

## Purpose

Circuit Prototyper I is a connection hub for developing and learning electronics. It supplies, measures, analyzes and tests a circuit board, device or prototype, with built-in functions and with external devices.

- **Stated:** the functions fall into four groups: built-in, external by cable, the development PC, and attachable devices.
- **Stated:** built in are a function generator (square wave and PWM), a digital signal analyzer, a load simulation, a DC-DC power output and an ESP32 for internal use.
- **Stated:** external devices are a digital signal analyzer, a function generator, an oscilloscope, a Fluke 45 multimeter, a 24 V, 5 A power supply and a load simulation of at most 2 A.
- **Stated:** the development PC is used for project management, data logging, digital analysis and control of inputs and outputs.
- **Stated:** devices such as displays, sensors, button and LED panels and an ESP32 for tests can be attached to the hub. Maybe also motors with low current, up to 24 V and 4 A.
- **Stated:** cables run from the hub's input and output ports to a prototype board or product. In some cases the hub probably only passes a connection through.
- **Stated:** the hub measures temperature with a type K thermocouple, a MAX6675 module and an ESP32-S3 N16R8. The first use is the hot side of a Peltier module.
- **Stated:** the ESP32-S3 controls the power of a TEC1-12710 Peltier module (12 V, 10 A) with PWM, using the thermocouple as feedback.
- **Stated:** the first version supplies up to 35 V and about 3 A. 36 V and 5 A is a later goal.
- **Assumed:** Stefan is the first user, and learners with little experience come next.

## Open decisions

Routing is decided: each instrument gets its own fixed port, and cables are moved by hand in the first version. These points are still open.

1. **Are the analyzer, function generator and load simulation really meant to exist both built in and external?** The overview lists them in both groups. Assumed yes.
2. **Which ESP32 is used inside the hub?** The overview says "ESP32C", which can mean a chip from the C series. Earlier choices name the ESP32-S3 N16R8, and the Peltier code is written for it. Assumed the ESP32-S3.
3. **Does the Peltier with thermocouple stay in the hub?** It is not in the overview. It stays in this spec until Stefan decides.
4. **How far should the built-in functions go?** Open are the highest frequency of the generator, the speed of the analyzer and the current of the built-in load simulation.
5. **Which oscilloscope, digital analyzer, function generator and load simulation?** The external models set the connectors, the input limits and the signal speed the hub must pass. Assumed at least 1 MHz.
6. **Should the hub show its own output voltage and current?** Assumed yes, on a small panel meter or through the ESP32, so the Fluke 45 stays free for the circuit.
7. **What is the budget, and which other parts and tools are available?** Not stated yet.
8. **Which dedicated supply will power the Peltier later?** For testing, Stefan uses a separate supply. Assumed for later: 12 V and at least 12 A, because 12 V at 10 A already takes all 120 W of the Mean Well supply.

## Available power parts

These parts reach about 35 V at 3 A, not 36 V at 5 A. Stefan lowered the first version to match them.

| Part | Limits |
| --- | --- |
| Mean Well mains supply | 24 V DC, 5 A (120 W) |
| [TinyTronics step-up converter](<https://www.tinytronics.nl/en/power/voltage-converters/boost-(step-up)-converters/dc-dc-adjustable-step-up-boost-converter-150w-with-current-limiter>) | 10–32 V in, 12–35 V out. 100 W without a fan, 150 W with one. No short-circuit protection |

- **Current at 35 V:** about 2.9 A without a fan. With a fan, at most 3.3 A, because the supply gives 120 W and the converter is at best 96% efficient.
- **Low voltages:** a step-up converter cannot go below its input, so from 24 V it gives roughly 24–35 V. Separate converters on the hub's circuit board will make lower voltages such as 5 V and 12 V.
- **Protection:** the hub needs its own fuse and fast output cut-off, because the converter has no short-circuit protection.

## Device groups

This grouping comes from Stefan's overview of 27 December 2026.

| Group | Devices |
| --- | --- |
| Built-in functions | Function generator (square wave and PWM), digital signal analyzer, load simulation, DC-DC power output, ESP32 for internal use |
| External, by cable | Digital signal analyzer, function generator, oscilloscope, Fluke 45 multimeter, 24 V 5 A power supply, load simulation of at most 2 A |
| Development PC | Project management, data logging, digital analysis, control of inputs and outputs |
| Attachable devices | ESP32 for tests, ZJY 1.54" IPS display, HW-373 V1.2.1, button panel, LED test panel, and for example a 128 × 64 OLED, sensors or small motors |

The [HW-373 V1.2.1](https://botland.store/chargers/16979-li-ion-charger-hw-373-v121-tp4056-1s-37v-usb-type-c-with-protection-5904422326708.html) is a charger for one lithium-ion cell. It needs 5 V and charges to 4.2 V with at most 1 A.

## Ports for external devices

The hub adds safe, labelled connections for the external devices. The connection types and protection are proposed.

| Device | Connection on the hub | What the hub adds |
| --- | --- | --- |
| Fluke 45 multimeter | Banana sockets | A fixed voltage point, or a place in the supply line to measure current |
| Oscilloscope | 2 BNC sockets | Direct path to a test point |
| Digital signal analyzer | 8-channel pin header | Keeps higher voltages away from its logic inputs |
| Function generator | BNC socket | Switch to disconnect it, and protection against voltage coming back |
| Load simulation | Banana sockets | Fuse for its 2 A limit |
| Power supply | Power input | Fuse and protection against a reversed connection |

Use the Fluke 45's 10 A input for current in the supply line. Its 100 mA input takes at most 300 mA and has a 500 mA fuse, according to the [Fluke 45 manual](https://gab.wallawalla.edu/~larry.aamodt/engr325/fluke45.pdf).

## Temperature measurement

The ESP32-S3 reads one type K thermocouple through a MAX6675 module. Stefan has ordered the [module with thermocouple](https://www.tinytronics.nl/en/sensors/temperature/max6675-thermocouple-module-with-thermocouple-0-600-degrees).

| Property | Value |
| --- | --- |
| Range | 0–600 °C, limited by the supplied thermocouple. The MAX6675 itself reads up to 1024 °C |
| Step size | 0.25 °C |
| Chip error at 3.3 V | ±2 °C up to 700 °C, plus up to ±3 °C from the chip's own temperature compensation. The thermocouple adds its own error |
| Speed | A new value takes about 0.2 s. Assumed: one reading every 0.5 s |
| Supply | 3.0–5.5 V. The hub uses 3.3 V, because the ESP32-S3 works at 3.3 V |

- **Hot side only:** Stefan measures the hot side, because overheating is the risk. The MAX6675 reads from 0 °C up, which is enough for that.
- **Sources:** [MAX6675 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max6675.pdf) and [Arduino library](https://github.com/RobTillaart/MAX6675).

## Peltier control

The ESP32-S3 lowers the Peltier's power as its hot side gets warmer, and switches it off when it gets too hot. The module, the switch-off temperature, the cooling and the separate test supply are stated. The other values are assumed.

| Property | First version target |
| --- | --- |
| Peltier module | TEC1-12710, 12 V, 10 A (120 W) |
| Control | PWM at 1 kHz, adjusted every 0.5 s |
| Target temperature, hot side | 50 °C, adjustable |
| Switch-off temperature, hot side | 100 °C, adjustable |
| Cooling | Heatsink on the hot side, and 2 fans of 12 V, 120 mA each to carry off the warm and the cold air |
| Supply | Separate 12 V supply for testing, a dedicated one later |
| At power-up | Off until the user starts it |

- **Upper limit:** the solder in the TEC1-12710 melts at 138 °C according to its [datasheet](<https://www.tinytronics.nl/product_files/006515_Data_sheet_of_TEC1-12710(40X40)_peltier_element.pdf>). The 200 °C that Stefan first named is above that, so the switch-off must stay well below 138 °C.
- **Faults that switch it off:** a hot side above the limit, a broken thermocouple, a missing module, or no temperature rise after the start. It stays off until the user clears the fault.
- **Second protection:** a thermal switch on the heatsink cuts the power without the ESP32-S3, because a failed MOSFET can stay switched on.
- **Fans:** they run whenever the 12 V supply is on, so the heatsink keeps cooling after the Peltier is switched off.

## Target numbers

The last column shows which numbers Stefan stated. Every assumed number can still be corrected.

| Function | First version target | Basis |
| --- | --- | --- |
| Main output, maximum | 35 V, about 3 A with a fan | Stated |
| Main output, adjustment | 24–35 V, with adjustable current limit | Assumed |
| Low-voltage output | Adjustable from about 1 V to 20 V, up to 5 A, with adjustable current limit | Assumed |
| Fixed outputs | 3.3 V and 5 V, 1 A each | Assumed |
| Power input | External Mean Well supply, 24 V DC, 5 A (120 W) | Stated |
| Panel meter | Output voltage and current, within 1% | Assumed |
| Oscilloscope paths | 2, at least 1 MHz | Assumed |
| Digital paths | 8, for 3.3 V and 5 V logic | Assumed |
| Generator path | 1, at least 1 MHz | Assumed |
| Temperature input | 1 type K thermocouple, 0–600 °C | Stated |
| Prototype ports | Pin headers for signals, screw terminals for power, each with ground | Assumed |
| Built-in function generator | Square wave and PWM, highest frequency still open | Stated |
| External load simulation | At most 2 A | Stated |
| Attachable devices | Up to 24 V and 4 A | Stated |

All outputs share the 120 W input, minus heat loss and what the hub itself uses. They cannot all run at full load together.

An attached motor at 24 V and 4 A takes 96 W, which leaves at most 24 W for everything else.

## Example circuits it must support

The first version is done when a user can power and measure these six circuits through the hub without rewiring the instruments. The Peltier module is stated, the other five are assumed.

| Circuit | What it proves |
| --- | --- |
| LED and resistor | Fixed output, with voltage and current on the Fluke 45 |
| 555 timer blinker | Oscilloscope and digital analyzer on the same signal |
| Op-amp audio amplifier | Generator signal in, oscilloscope on input and output |
| Microcontroller with an I²C sensor | Digital analyzer logging the data lines |
| 24 V motor switched by a MOSFET | PWM from the generator, high current and output protection |
| Peltier module | PWM control on the hot side's temperature, and safe switch-off |

## Safety limits

The hub never connects to mains, and must never be used to pass mains to an instrument. These limits are proposed.

- The output starts switched off, with a low current limit.
- A short circuit on any output must not damage the hub.
- The hub shuts its output down when it overheats, and has a fuse on the power input.
- Signal paths survive reversed connections and any voltage the hub itself can supply.
- All instruments share one ground point, the negative side of the supply. An oscilloscope's ground clip is usually connected to mains earth, and a USB analyzer usually shares the computer's ground. A ground clip on any other point can short the circuit.
- The thermocouple's negative wire is connected to ground, so its metal tip may only touch insulated surfaces, such as the ceramic side of a Peltier module.
- A load simulation turns power into heat: 2 A at 35 V is 70 W. The built-in one needs its own limit, a heatsink and a temperature switch-off.
- Outputs for motors are protected against the voltage a motor sends back when it stops.

## Not in the first version

These are left out to keep the first build achievable, and can be added later.

- Built-in multimeter or oscilloscope
- One PC program that controls all external devices together
- Battery operation
- 36 V at 5 A, which needs a supply of more than 200 W and a heavier converter
