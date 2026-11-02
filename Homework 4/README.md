# Homework 4 - Smart Lamp Controller

## Requirements

1. **Operating Modes**: Cycles between `OFF`, `DIM` (~25% brightness), `FULL` (100% brightness), and `BLINK` (500 ms ON, 500 ms OFF) on button release.
2. **Independent Operations**: Uses non-blocking timing for lamp effects alongside an independent system heartbeat on the built-in LED (500 ms toggle).
3. **Short and Long Presses**: Short presses cycle through the operating modes on release; a long press (≥ 1000 ms) immediately turns the lamp `OFF`.
4. **Interrupt-Assisted Button Handling**: A falling-edge GPIO interrupt detects button activity and sets a volatile event flag, triggering the non-blocking software debouncer and press classifier in the main loop while preserving all press behaviors.

## Additional Features

1. **Double-Click Detection**: A double-click within 350 ms switches the lamp directly to `FULL` mode; if only a single click is recorded within the 350 ms window, the mode cycles normally.
2. **Extended Modes Range**: Includes a smooth `BREATHING` effect, a Morse code `SOS` pattern (`... --- ...`), and additional PWM brightness levels (`LOW` at duty 30/255 and `HIGH` at duty 150/255).

## Hardware and Components

### Components List

| Quantity | Component |
| :---: | :--- |
| 1 | Espressif ESP32 Dev Module |
| 1 | Large Breadboard |
| 1 | 220 Ω Resistor |
| 1 | Red LED |
| 1 | Push Button |

### Pin Assignments

| Pin | Component | Configuration |
| :--- | :--- | :--- |
| `GPIO21` | Push Button | `INPUT_PULLUP` (Active LOW, `FALLING` interrupt) |
| `GPIO18` | Red LED | `OUTPUT` / PWM |
| `GPIO2` | Built-in LED | `OUTPUT` (System Heartbeat) |

## Implementation Plan

The push button is configured using the ESP32's internal pull-up resistor (`INPUT_PULLUP`), keeping `GPIO21` at logic `HIGH` when idle and pulling it to `LOW` when pressed.

### Schematics

#### Breadboard view
<img src="schematics/SmartLampSchematic_schem.jpg" alt="Smart Lamp Schematic" width="600">

#### Circuit View
<img src="schematics/SmartLampSchematic_circuit.jpg" alt="Smart Lamp Circuit" height="500">

#### Physical Circuit
<img src="images/PhysicalCircuit.jpeg" alt="Physical Circuit" height="430">

### Key Design Decisions

- **Interrupts**: A minimal ISR (`handleButtonInterrupt`) attached to the `FALLING` edge of `GPIO21` sets `pushButtonEvent = true`, delegating all state logic to the main loop.
- **Debouncing**: When `pushButtonEvent` is set, `updateButton()` tracks pin stability using `millis()` and only registers state transitions after a 30 ms debounce window (`debounceDelay`), resetting the event flag once the interaction completes.
- **Non-Blocking Timings**: Every periodic or timed task (button debounce (30 ms), double-click window (350 ms), long-press detection (1000 ms), heartbeat (500 ms), blink mode (500 ms), breathing fade steps (30 ms), and SOS Morse steps) uses `millis()` delta comparisons (`currentTime - prevTime >= interval`) rather than `delay()`, ensuring all operations run normally.

## Demo

<video src="Demo.mp4" controls width="600">
  Your browser does not support the video tag. <a href="Demo.mp4">Download Demo.mp4</a>
</video>

[Watch Demo Video (Demo.mp4)](Demo.mp4)
