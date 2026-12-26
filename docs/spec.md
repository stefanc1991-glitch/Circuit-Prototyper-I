# Circuit Prototyper I: first version spec

Draft for correction, 26 December 2026. Items marked **Stated** come from Stefan. Items marked **Assumed** are proposals to confirm or change.

## Purpose

Circuit Prototyper I is a connection hub for developing and learning electronics. It powers a circuit, measures it, and shows its analog and digital signals in one place.

- **Stated:** an external power supply plugs into the hub, and the hub offers a variety of connections to the circuit.
- **Stated:** multimeter and bench power supply functions are part of the product, with up to 35 V and about 3 A in the first version. 36 V and 5 A is a later goal.
- **Assumed:** Stefan is the first user, and learners with little experience come next.

## Open decisions

Power is decided: the hub makes its own voltages, with converters on its own circuit board. These points are still open.

1. **How fast are the signals to view?** Assumed up to 1 MHz analog, which covers audio, sensors and most motor control. Faster signals raise cost and difficulty.
2. **Where do results appear?** Assumed a small built-in screen for readings, and a computer over USB for waveforms.
3. **What is the budget, and which parts and tools are already available?** The power parts are listed below. Budget, tools and other parts are not stated yet.

## Available power parts

These parts reach about 35 V at 3 A, not 36 V at 5 A. Stefan lowered the first version to match them.

| Part | Limits |
| --- | --- |
| Mean Well mains supply | 24 V DC, 5 A (120 W) |
| [TinyTronics step-up converter](<https://www.tinytronics.nl/en/power/voltage-converters/boost-(step-up)-converters/dc-dc-adjustable-step-up-boost-converter-150w-with-current-limiter>) | 10–32 V in, 12–35 V out. 100 W without a fan, 150 W with one. No short-circuit protection |

- **Current at 35 V:** about 2.9 A without a fan. With a fan, at most 3.3 A, because the supply gives 120 W and the converter is at best 96% efficient.
- **Low voltages:** a step-up converter cannot go below its input, so from 24 V it gives roughly 24–35 V. Separate converters on the hub's circuit board will make lower voltages such as 5 V and 12 V.
- **Protection:** the hub needs its own fuse and fast output cut-off, because the converter has no short-circuit protection.

## Target numbers

The power input and the maximum output follow from Stefan's parts. Every other number is an assumption to correct.

| Function | First version target | Basis |
| --- | --- | --- |
| Main output, maximum | 35 V, about 3 A with a fan | Stated |
| Main output, adjustment | 24–35 V, with adjustable current limit | Assumed |
| Low-voltage output | Adjustable from about 1 V to 20 V, up to 5 A, with adjustable current limit | Assumed |
| Fixed outputs | 3.3 V and 5 V, 1 A each | Assumed |
| Power input | External Mean Well supply, 24 V DC, 5 A (120 W) | Stated |
| DC voltage measurement | Up to ±50 V, within 0.5% | Assumed |
| DC current measurement | 1 mA to 5 A, within 1% | Assumed |
| Resistance | 1 Ω to 1 MΩ, plus continuity and diode test | Assumed |
| Analog signals | 2 channels, 1 MHz bandwidth, 10 million samples per second each | Assumed |
| Digital signals | 8 channels, 3.3 V and 5 V logic, 20 million samples per second | Assumed |
| Digital decoding | UART, I²C and SPI | Assumed |
| Circuit connections | Breadboard, jumper headers, screw terminals, banana sockets | Assumed |

All outputs share the 120 W input, minus heat loss and what the hub itself uses. They cannot all run at full load together.

## Example circuits it must support

The first version is done when a user can power, measure and understand these five circuits with the hub alone. All five are assumed.

| Circuit | What it proves |
| --- | --- |
| LED and resistor | Fixed output, voltage, current and resistance readings |
| 555 timer blinker | Slow analog and digital signals side by side |
| Op-amp audio amplifier | Clean analog waveform at audio frequencies |
| Microcontroller with an I²C sensor | Digital capture and decoding |
| 24 V motor switched by a MOSFET | High-current output, current limit and protection |

## Safety limits

The hub never connects to mains, and its inputs must never be used to measure mains. These limits are proposed.

- The output starts switched off, with a low current limit.
- A short circuit on any output must not damage the hub.
- The hub shuts its output down when it overheats, and has a fuse on the power input.
- Measurement inputs survive reversed connections and any voltage the hub itself can supply.
- The computer connection is electrically isolated, so a wiring mistake cannot reach the computer.

## Not in the first version

These are left out to keep the first build achievable, and can be added later.

- Signal generator
- AC voltage and current measurement
- Battery operation
- Wireless connection
- 36 V at 5 A, which needs a supply of more than 200 W and a heavier converter
