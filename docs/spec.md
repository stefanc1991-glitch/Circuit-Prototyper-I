# Circuit Prototyper I: first version spec

Draft for correction, 26 December 2026. Items marked **Stated** come from Stefan. Items marked **Assumed** are proposals to confirm or change.

## Purpose

Circuit Prototyper I is a connection hub for developing and learning electronics. It powers a circuit safely and connects it to separate bench instruments from one place.

- **Stated:** an external power supply plugs into the hub, and the hub offers a variety of connections to the circuit.
- **Stated:** the instruments are a Fluke 45 multimeter, an oscilloscope for signals, a USB digital analyzer for logging and analysis, and a signal generator for PWM and other signals.
- **Stated:** instruments plug into the hub's circuit board, and cables run from its input and output ports to a prototype board or product. In some cases the hub probably only passes a connection through.
- **Stated:** the first version supplies up to 35 V and about 3 A. 36 V and 5 A is a later goal.
- **Assumed:** Stefan is the first user, and learners with little experience come next.

## Open decisions

Routing is decided: each instrument gets its own fixed port, and cables are moved by hand in the first version. These points are still open.

1. **Which oscilloscope, digital analyzer and signal generator?** The models set the connectors, the input limits and the signal speed the hub must pass. Assumed at least 1 MHz.
2. **What should the ESP32 do?** Stefan will probably add functions around an ESP32, such as measuring the voltage on active ports. Assumed to sit on the hub's own circuit board and to be optional in the first version.
3. **Should the hub show its own output voltage and current?** Assumed yes, on a small panel meter or through the ESP32, so the Fluke 45 stays free for the circuit.
4. **What is the budget, and which other parts and tools are available?** Not stated yet.

## Available power parts

These parts reach about 35 V at 3 A, not 36 V at 5 A. Stefan lowered the first version to match them.

| Part | Limits |
| --- | --- |
| Mean Well mains supply | 24 V DC, 5 A (120 W) |
| [TinyTronics step-up converter](<https://www.tinytronics.nl/en/power/voltage-converters/boost-(step-up)-converters/dc-dc-adjustable-step-up-boost-converter-150w-with-current-limiter>) | 10–32 V in, 12–35 V out. 100 W without a fan, 150 W with one. No short-circuit protection |

- **Current at 35 V:** about 2.9 A without a fan. With a fan, at most 3.3 A, because the supply gives 120 W and the converter is at best 96% efficient.
- **Low voltages:** a step-up converter cannot go below its input, so from 24 V it gives roughly 24–35 V. Separate converters on the hub's circuit board will make lower voltages such as 5 V and 12 V.
- **Protection:** the hub needs its own fuse and fast output cut-off, because the converter has no short-circuit protection.

## Instruments the hub connects

The hub adds safe, labelled connections. The instruments do the measuring. The connection types and protection are proposed.

| Instrument | Connection on the hub | What the hub adds |
| --- | --- | --- |
| Fluke 45 multimeter | Banana sockets | Selects a voltage point, or places the meter in the supply line to measure current |
| Oscilloscope | 2 BNC sockets | Direct path to a chosen test point |
| USB digital analyzer | 8-channel pin header | Keeps higher voltages away from its logic inputs |
| Signal generator | BNC socket | Switch to disconnect it, and protection against voltage coming back |

Use the Fluke 45's 10 A input for current in the supply line. Its 100 mA input takes at most 300 mA and has a 500 mA fuse, according to the [Fluke 45 manual](https://gab.wallawalla.edu/~larry.aamodt/engr325/fluke45.pdf).

## Target numbers

The power input and the maximum output follow from Stefan's parts. Every other number is an assumption to correct.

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
| Prototype ports | Pin headers for signals, screw terminals for power, each with ground | Assumed |

All outputs share the 120 W input, minus heat loss and what the hub itself uses. They cannot all run at full load together.

## Example circuits it must support

The first version is done when a user can power and measure these five circuits through the hub without rewiring the instruments. All five are assumed.

| Circuit | What it proves |
| --- | --- |
| LED and resistor | Fixed output, with voltage and current on the Fluke 45 |
| 555 timer blinker | Oscilloscope and digital analyzer on the same signal |
| Op-amp audio amplifier | Generator signal in, oscilloscope on input and output |
| Microcontroller with an I²C sensor | Digital analyzer logging the data lines |
| 24 V motor switched by a MOSFET | PWM from the generator, high current and output protection |

## Safety limits

The hub never connects to mains, and must never be used to pass mains to an instrument. These limits are proposed.

- The output starts switched off, with a low current limit.
- A short circuit on any output must not damage the hub.
- The hub shuts its output down when it overheats, and has a fuse on the power input.
- Signal paths survive reversed connections and any voltage the hub itself can supply.
- All instruments share one ground point, the negative side of the supply. An oscilloscope's ground clip is usually connected to mains earth, and a USB analyzer usually shares the computer's ground. A ground clip on any other point can short the circuit.

## Not in the first version

These are left out to keep the first build achievable, and can be added later.

- Built-in multimeter, oscilloscope, digital analyzer or signal generator
- Software that reads the instruments together
- Battery operation
- 36 V at 5 A, which needs a supply of more than 200 W and a heavier converter
