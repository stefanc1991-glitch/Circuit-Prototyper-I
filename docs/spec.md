# Circuit Prototyper I: first version spec

Draft for correction, 26 December 2026. Items marked **Stated** come from Stefan. Items marked **Assumed** are proposals to confirm or change.

## Purpose

Circuit Prototyper I is a connection hub for developing and learning electronics. It powers a circuit, measures it, and shows its analog and digital signals in one place.

- **Stated:** an external power supply plugs into the hub, and the hub offers a variety of connections to the circuit.
- **Stated:** multimeter and bench power supply functions are part of the product, with up to 36 V and 5 A for the circuit.
- **Assumed:** Stefan is the first user, and learners with little experience come next.

## Open decisions

The first decision changes the design most, because it sets how much power electronics the hub contains.

1. **Does the hub regulate the power itself?** Assumed yes: a fixed DC supply plugs in, and the hub sets voltage and current limit. The simpler alternative is to plug in an adjustable bench supply and have the hub only switch, protect and measure it.
2. **How fast are the signals to view?** Assumed up to 1 MHz analog, which covers audio, sensors and most motor control. Faster signals raise cost and difficulty.
3. **Where do results appear?** Assumed a small built-in screen for readings, and a computer over USB for waveforms.
4. **What is the budget, and which parts and tools are already available?** Not stated yet.

## Target numbers

Only the 36 V and 5 A maximum is stated. Every other number is an assumption to correct.

| Function | First version target | Basis |
| --- | --- | --- |
| Main output, maximum | 36 V, 5 A (180 W) | Stated |
| Main output, adjustment | From about 1 V, with adjustable current limit | Assumed |
| Fixed outputs | 3.3 V and 5 V, 1 A each | Assumed |
| Power input | External certified 48 V DC supply, 240 W | Assumed |
| DC voltage measurement | Up to ±50 V, within 0.5% | Assumed |
| DC current measurement | 1 mA to 5 A, within 1% | Assumed |
| Resistance | 1 Ω to 1 MΩ, plus continuity and diode test | Assumed |
| Analog signals | 2 channels, 1 MHz bandwidth, 10 million samples per second each | Assumed |
| Digital signals | 8 channels, 3.3 V and 5 V logic, 20 million samples per second | Assumed |
| Digital decoding | UART, I²C and SPI | Assumed |
| Circuit connections | Breadboard, jumper headers, screw terminals, banana sockets | Assumed |

The input is rated above 180 W because the hub loses some power as heat and also has to run itself.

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
