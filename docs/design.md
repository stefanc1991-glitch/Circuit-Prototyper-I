# Circuit Prototyper I: system design

Draft, 26 December 2026. The hub powers the circuit and connects it to separate bench instruments, which do the measuring. This draft is based on the [first version spec](spec.md).

## Block diagram

![Block diagram: power and instruments run through the hub to the prototype](block-diagram.png)

The supply, the converters, the four instruments, the pass-through connections and the ports for cables to the prototype come from Stefan. The signal guards, panel meter and all other numbers are proposals. The Mean Well supply stays outside the hub, so no mains voltage enters it.

## Ports

Instruments stay plugged in on one side of the circuit board. Cables on the other side run to the prototype board or product.

| Path | Instrument side | Prototype side |
| --- | --- | --- |
| PC, then USB digital analyzer | 8-channel pin header | Digital port: 8 channels and ground |
| Oscilloscope | 2 BNC sockets | 2 measuring points, each with ground |
| Fluke 45 | Banana sockets | Voltage measuring point, or in line with the power output |
| Signal generator | BNC socket | Signal port with ground |
| Mean Well supply | Power input | Power output: 24–35 V, 1–20 V, 3.3 V and 5 V |

The connector types and channel counts are proposals.

## ESP32 extra

Stefan will probably add functions around an ESP32, such as measuring the voltage on active ports. This draft assumes the ESP32 sits on the hub's own circuit board.

- An ESP32 works at 3.3 V, so each measured port needs a voltage divider and protection before its signal reaches the ESP32.
- It could also take over the panel meter's job of showing output voltage and current.
- The output protection keeps working without it, so a software fault cannot leave a short circuit powered.
- The first board can reserve space and connections for it, even if the software comes later.

## Choices still open

Decided: each instrument gets its own fixed port, and cables are moved by hand in the first version. The instrument models matter most now, because they set the connectors and voltage limits.

| Block | Choice | Proposal |
| --- | --- | --- |
| Instrument ports and signal guards | Oscilloscope, analyzer and generator models | Not stated yet |
| Signal paths | Fastest signal the board must pass | At least 1 MHz |
| ESP32 | On the hub's board or outside it | On the board |
| ESP32 | What it does besides measuring port voltages | Show output voltage and current |
| Voltage converters | Step-up as a bought module or designed onto the board | Bought module for the prototype, own design later |
| Prototype ports | Which connectors come first | Pin headers for signals and screw terminals for power |
| All | Budget | Not stated yet |

The hub joins all instrument grounds at the negative side of the supply. An oscilloscope's ground clip on any other point can short the circuit, because it is usually connected to mains earth.
