# Homework 5 - Stop the Counter!

## Game Description

*Stop the Counter!* is a fast-paced reflex game built on an ESP32 and a 4-digit 7-segment display. At the start of each round, a random target number (`0`–`9999`) is displayed. Once you start the round, a `3 - 2 - 1` intro plays, followed by a rapid countdown starting above the target. Your goal is to stop the counter as close to the target number as possible—without letting it hit zero!

## Controls

- **JOY_UP** — Push the joystick forward to start the round (`3 -> 2 -> 1` intro, followed by the main countdown).
- **JOY_PRESS (SW)** — Press the joystick button to freeze the countdown and calculate your score.
- **JOY_DOWN** — Pull the joystick backward after a round ends to generate a new target and start a new round.

> **Secret Bonus — Hacker Mode:**  
> After a round ends, flick **`JOY_LEFT` $\rightarrow$ `JOY_RIGHT` $\rightarrow$ `JOY_LEFT` $\rightarrow$ `JOY_RIGHT`** to enter Hacker Mode and secretly edit your stopped value:
> - **`JOY_LEFT` / `JOY_RIGHT`** — Move the cursor across the 4 digits (the selected digit blinks every `500 ms`; blank digits show a blinking decimal point).
> - **`JOY_UP` / `JOY_DOWN`** — Increment or decrement the selected digit (`0`–`9`).
> - **`JOY_PRESS`** — Confirm the edited number, update the display, and reprint the recalculated error and score.

## Requirements

1. **Target Number & Initial State** — Display a target number (`0`–`9999`) at startup before the countdown begins.
2. **Starting the Countdown** — Start from a value higher than the target at a playable speed (~3s reaction window) and automatically stop at `0`.
3. **Stopping & Scoring** — Freeze the display on button press, compute $\text{Error} = |\text{Stopped Value} - \text{Target}|$, and print stats to the Serial Monitor.
4. **Resetting & Replaying** — Allow resetting for new rounds using dead zones, axis/button edge detection, and button debouncing.
5. **Display Formatting & Leading Zeros** — Blank leading zeros using segment patterns while keeping `0` visible on the rightmost digit.
6. **Bitwise Display Control** — Drive the 74HC595 shift register manually using `uint8_t` bitmasks and bitwise operators (`~`, `>>`, `&`).
7. **Non-Blocking Implementation** — Use `millis()` exclusively without `delay()`, keeping the 4-digit display multiplexed continuously.

## Additional Features

- **Random Target Generation** — Uses `esp_random()` to generate a new target (`0`–`9999`) every round.
- **High Score Tracking** — Computes a percentage score ($0\text{–}100\%$) based on error and tracks `bestScore` across rounds.
- **3-2-1 Countdown-to-Start** — Non-blocking 3-second intro animation before the counter begins dropping.
- **Hacker Mode** — secret post-round digit editor with a 500ms blinking cursor cue (to enter hacker mode press: `L -> R -> L -> R`).
- **Independent Heartbeat LED** — Non-blocking 500ms status blink on the ESP32 built-in LED.

## Hardware and Components

### Components List

| Quantity | Component |
| :---: | :--- |
| 1 | Espressif ESP32 Dev Module |
| 1 | Large Breadboard |
| 1 | SN74HC595 8-Bit Shift Register |
| 1 | 4-Digit 7-Segment Display (5461AS-1, Common Cathode) |
| 8 | $1\text{ k}\Omega$ Current-Limiting Resistors |
| 1 | $100\text{ nF}$ Decoupling Capacitor |
| 1 | Dual-Axis Analog Joystick with Push Button |

### Pinouts

| Signal / Component | Symbol in Code | ESP32 Pin | Configuration / Notes |
| :--- | :--- | :---: | :--- |
| 74HC595 Data (`DS`) | `SHR_DS` | `GPIO 32` | `OUTPUT` |
| 74HC595 Shift Clock (`SHCP`) | `SHR_SHCP` | `GPIO 25` | `OUTPUT` |
| 74HC595 Latch Clock (`STCP`) | `SHR_STCP` | `GPIO 33` | `OUTPUT` |
| Display Digit 1 (Leftmost) | `displayDigits[0]` | `GPIO 26` | `OUTPUT` (Active `LOW`) |
| Display Digit 2 | `displayDigits[1]` | `GPIO 27` | `OUTPUT` (Active `LOW`) |
| Display Digit 3 | `displayDigits[2]` | `GPIO 14` | `OUTPUT` (Active `LOW`) |
| Display Digit 4 (Rightmost) | `displayDigits[3]` | `GPIO 23` | `OUTPUT` (Active `LOW`) |
| Joystick X-Axis | `JOY_X` | `GPIO 4` | `INPUT` (12-bit ADC) |
| Joystick Y-Axis | `JOY_Y` | `GPIO 0` | `INPUT` (12-bit ADC) |
| Joystick Push Button (`SW`) | `JOY_SW` | `GPIO 15` | `INPUT_PULLUP` (Active `LOW`) |
| ESP32 Built-in LED | `builtInLED` | `GPIO 2` | `OUTPUT` |

## Implementation Overview

- **Joystick & Internal Pull-Up** — `JOY_SW` is configured with `INPUT_PULLUP` and debounced over a `30 ms` window with edge detection. While the button is physically held down, X/Y analog tilts are ignored to prevent accidental resets.
- **Adaptive Countdown Logic** — For `target < 7000`, the counter starts at `target + 3000` at `1 ms/unit` (~3s window). For `target >= 7000`, it starts at `9999` and dynamically scales `timePerUnit = 3000 / (9999 - target)` so high targets (e.g., `9870`) still provide a fair ~3s reaction time.
- **Anti-Ghosting & Multiplexing** — Digits are refreshed every `2 ms`. All digit pins are deactivated (`DIGIT_OFF`) *before* shifting and latching the next byte into the 74HC595, eliminating segment ghosting. Leading zeros are replaced in `displayBuffer` with `0b00000000`.
- **Scoring Formula** — Errors $< 170$ yield $100\%$, errors $\ge 350$ yield $0\%$, and values in $[170, 350]$ scale linearly via $\lfloor \frac{(350 - \text{error}) \times 100}{180} \rfloor$.

### Schematics & Circuit Photos

#### Breadboard View
<img src="schematics/StopTheCounter_bb.jpg" alt="Breadboard Wiring" width="600">

#### Circuit Schematic
<img src="schematics/StopTheCounter_schem.jpg" alt="Circuit Schematic" width="600">

#### Assembled Physical Circuit
<img src="images/PhysicalCircuit.jpeg" alt="Physical Circuit" width="500">

### Project Structure

```text
Homework 5/
├── include/
│   ├── pinout.h      # Hardware GPIO pin definitions
│   ├── display.h     # Segment bitmasks, display constants & declarations
│   ├── joystick.h    # Joystick dead zones, timings & action enum
│   ├── gameLogic.h   # Game timing constants & state machine declarations
│   └── led.h         # Built-in LED heartbeat declarations
├── src/
│   ├── main.cpp      # Hardware setup() and non-blocking loop()
│   ├── display.cpp   # 74HC595 bitwise shifting, multiplexing & digitEdit()
│   ├── joystick.cpp  # ADC reading, dead zones, debounce & edge detection
│   ├── gameLogic.cpp # Countdown logic, scoring, hackerMode() & gameFlow()
│   └── led.cpp       # Independent 500ms LED toggle
├── schematics/       # Fritzing source (.fzz), breadboard & schematic images
└── images/           # Photo of the assembled hardware setup
```

## Video Demonstration

- **YouTube Link:** *[[Demo right here](https://www.youtube.com/watch?v=TpELuonl8EY)]*
