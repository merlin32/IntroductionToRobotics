# Homework 6 - Three-Floor Elevator Controller

## Project Description

A real-time **Three-Floor Elevator Simulator** built on an ESP32 using the **native ESP-IDF framework** and **FreeRTOS**. The system models realistic elevator operation across 3 floors displayed on a 7-segment display, with each floor having a corresponding request button and an LED to show whether the floor was requested or not, a doors control button, an emergency stop button, a movement status LED, and a passive buzzer that indicates specific door operations and plays elevator music.

## Controls & Operating States

### Button Controls
- **Floor 1, 2, and 3 Buttons** — Request the elevator to travel to the selected floor and light up its indicator LED (current floor can't be requested).
- **Doors Control Button** — Holds open doors when a request is pending, or reopens closing doors (`1 s` on click, or continuously while held).
- **Emergency Stop Button** — Halts the elevator mid-movement on press; holding for `1 s` resets the fault, keeps only the current target floor, and resumes travel.

### Elevator Operating States
- **Doors Open** — Stationary with doors open (`2 s` after arrival, or `1 s` after reopening) before servicing the next request.
- **Doors Closing** — Closes the doors over `2 s` while playing a short warning beep (`300 ms`).
- **Moving** — Travels one floor every `3 s`, updating the 7-segment display, blinking the status LED (`500 ms`), and playing elevator music.
- **Doors Opening** — Plays an arrival chime, opens the doors over `2 s`, and turns off the floor's request LED.
- **Emergency** — Stops movement, plays 3 warning beeps, fast-blinks the status LED (`200 ms`), and locks out other buttons until reset.

## Requirements / Main Features

1. **Initial State and Current Floor** — Start at Floor 1 with doors open and update the 7-segment display sequentially (`1 -> 2 -> 3`).
2. **Floor Request Buttons** — Read 3 floor buttons using software debouncing and edge detection across all states.
3. **Elevator Operating States** — Model Doors Open, Doors Closing (`2 s`), Moving (`3 s/floor`), and Doors Opening (`2 s`).
4. **Floor Request Indicators** — Turn ON a floor's LED when requested and turn it OFF once the doors open on arrival.
5. **Movement Indicator** — Blink the status LED every `500 ms` while moving and keep it OFF when stationary.
6. **Buzzer Notifications** — Generate non-blocking PWM tones via ESP32 LEDC for door closing and arrival.
7. **Request Queue** — Store pending requests in a queue with duplicate rejection so no requests are lost.
8. **Non-Blocking Implementation** — Use FreeRTOS tick elapsed-time checks without blocking delays.
9. **ESP-IDF Logging and Diagnostics** — Log state changes, requests, queue updates, and arrivals event-driven over Serial.
10. **Native ESP-IDF Implementation** — Use native ESP-IDF drivers (`gpio`, `ledc`, `esp_log`, FreeRTOS) in modular C++ files.

## Additional Features (Bonuses)

- **Intelligent Floor Scheduling** — Sorts pending requests in the current travel direction to service intermediate floors along the way.
- **Advanced Door Controls** — Interrupts doors closing to reopen for `1 s` on click, or holds doors open while pressed.
- **Emergency Stop / Fault Simulation** — Halts movement with a 3-beep alarm and `200 ms` LED blink; a `1 s` hold resets and finishes the remaining travel time.
- **Custom Sound Effects** — Distinct LEDC audio for door closing (`1000 Hz`), moving (6-note melody), emergency (3 beeps), and arrival (2-note chime).
- **Multiple FreeRTOS Tasks & Multicore Execution** — Runs 3 tasks pinned across Core 0 and Core 1, communicating safely via FreeRTOS queues and logging `[CORE 0]` / `[CORE 1]` affinity.

## Hardware and Components

### Components List

| Quantity | Component |
| :---: | :--- |
| 1 | Espressif ESP32 Dev Module |
| 1 | Large Breadboard |
| 1 | SN74HC595 8-Bit Shift Register |
| 1 | 7-Segment Display (Common Cathode) |
| 8 | $1\text{ k}\Omega$ Current-Limiting Resistors (7-Segment Display Pins) |
| 5 | $220\text{ }\Omega$ Current-Limiting Resistors (4 LEDs + 1 Passive Buzzer) |
| 1 | $100\text{ nF}$ Decoupling Capacitor (SN74HC595 Power Filtering) |
| 4 | LEDs (3 Floor Request Indicators + 1 Movement Status Indicator) |
| 1 | Passive Buzzer |
| 5 | Push Buttons (Floors 1–3, Doors Control, Emergency Stop) |

### Pinouts

| Signal / Component | Symbol in Code | ESP32 Pin | Configuration / Notes |
| :--- | :--- | :---: | :--- |
| 74HC595 Data (`DS`) | `SHR_DS` | `GPIO 32` | `GPIO_MODE_OUTPUT` |
| 74HC595 Shift Clock (`SHCP`) | `SHR_SHCP` | `GPIO 25` | `GPIO_MODE_OUTPUT` |
| 74HC595 Latch Clock (`STCP`) | `SHR_STCP` | `GPIO 33` | `GPIO_MODE_OUTPUT` |
| 7-Segment Common Pin | `DISPLAY_GPIO` | `GPIO 26` | `GPIO_MODE_OUTPUT` (Active `LOW`) |
| Floor 1 Button | `BTN_FLOORS[0]` | `GPIO 23` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| Floor 2 Button | `BTN_FLOORS[1]` | `GPIO 22` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| Floor 3 Button | `BTN_FLOORS[2]` | `GPIO 21` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| Doors Control Button | `BTN_DOORS_CONTROL` | `GPIO 14` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| Emergency Stop Button | `BTN_EMERGENCY` | `GPIO 13` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| Floor 1 Indicator LED | `LED_FLOORS[0]` | `GPIO 19` | `GPIO_MODE_OUTPUT` ($220\text{ }\Omega$ resistor) |
| Floor 2 Indicator LED | `LED_FLOORS[1]` | `GPIO 18` | `GPIO_MODE_OUTPUT` ($220\text{ }\Omega$ resistor) |
| Floor 3 Indicator LED | `LED_FLOORS[2]` | `GPIO 17` | `GPIO_MODE_OUTPUT` ($220\text{ }\Omega$ resistor) |
| Movement Status LED | `LED_ELEVATOR_STATUS` | `GPIO 16` | `GPIO_MODE_OUTPUT` ($220\text{ }\Omega$ resistor) |
| Passive Buzzer | `BUZZER_GPIO` | `GPIO 27` | `LEDC_CHANNEL_0` / `LEDC_TIMER_0` ($220\text{ }\Omega$ resistor) |

## Implementation Overview

### Controls & State Machine Implementation
- **State Machine (`elevator_simulation`)** — Non-blocking `switch (current_state)` loop over `DOORS_OPEN`, `DOORS_CLOSING`, `MOVING`, `DOORS_OPENING`, and `EMERGENCY` using `state_timer` and `xTaskGetTickCount()`.
- **Button Debouncing (`button_press`)** — Polls all 5 buttons every `10 ms` with a `30 ms` debounce window (`DEBOUNCE_INTERVAL`) and sends `ButtonEvent` transitions into `button_queue`.
- **Doors Control (`elevator_doors_control`)** — Sets `doors_held = true` while held (refreshing `state_timer = now` in `DOORS_OPEN`), or sets `doors_reopened = true` during `DOORS_CLOSING` to return to `DOORS_OPEN` for `DOORS_REOPEN_MS` (`1000 ms`).
- **Emergency Stop (`elevator_emergency_control`)** — Saves `elapsed_travel_ticks = now - state_timer` on press during `MOVING`. Holding for `EMERGENCY_RESET_MS` (`1000 ms`) clears `active_requests[1..n]` and restores `state_timer = xTaskGetTickCount() - elapsed_travel_ticks`.

### System Architecture & Peripherals
- **Multicore Tasks & Queues** — `Button Press` and `Elevator Logger` run on Core 0; `Elevator Sim` runs on Core 1 and owns all state variables via `button_queue` and `log_queue`, logging `[CORE 0]` / `[CORE 1]` via `xPortGetCoreID()`.
- **Directional Scheduler (`sort_active_requests`)** — Keeps the current destination at `active_requests[0]` and uses `should_swap()` to sort floors ahead of `current_floor` first before reversing direction.
- **Anti-Ghosting Display (`display_digit`)** — Blanks `DISPLAY_GPIO` (`DISPLAY_OFF`) and holds `SHR_STCP` low while shifting 8 bits into the 74HC595, then latches `SHR_STCP` high and restores `DISPLAY_ON`.
- **Non-Blocking Buzzer (`buzzer_play_tone` / `buzzer_play_melody`)** — Uses `xTaskGetTickCount()` and LEDC hardware PWM (`ledc_set_freq` / `ledc_set_duty_and_update`) to play tones and melodies without blocking.

### Schematics & Circuit Photos

#### Breadboard View
<img src="schematics/ThreeFloorElevator_bb.jpg" alt="Breadboard Wiring" width="600">

#### Circuit Schematic
<img src="schematics/ThreeFloorElevator_schem.jpg" alt="Circuit Schematic" width="600">

#### Assembled Physical Circuit
<img src="images/PhysicalCircuit.jpg" alt="Physical Circuit" height="600">

### Project Structure

```text
Homework_6/
├── include/
│   ├── buzzer.h        # LEDC buzzer pins, Note struct & playback declarations
│   ├── display.h       # 74HC595 pins, segment bitmasks & display declarations
│   ├── elevator.h      # State machine enum, queue event structs & timing constants
│   ├── leds.h          # Floor & status LED pins, blink intervals & declarations
│   ├── my_timers.h     # LEDC timer and PWM channel configuration declarations
│   └── push_buttons.h  # Button GPIOs, debounce interval & task declarations
├── src/
│   ├── main.cpp         # Native ESP-IDF app_main() entry point
│   ├── buzzer.cpp       # Non-blocking LEDC tone and melody state machines
│   ├── display.cpp      # 74HC595 bitwise shifting and anti-ghosting latch control
│   ├── elevator.cpp     # Core 1 simulation task, directional scheduler & Core 0 logger
│   ├── leds.cpp         # GPIO output setup, non-blocking blink & reset logic
│   ├── my_timers.cpp    # ESP-IDF LEDC timer and channel initialization
│   └── push_buttons.cpp # Core 0 button polling, 30ms debouncing & edge detection
├── schematics/          # Fritzing project (.fzz), breadboard & schematic diagrams
└── images/              # Photo of the assembled hardware setup
```

## Video Demonstration

- **YouTube Link:** *[[Demo right here](youtu.be/OHFfPg1GLNc)]*
