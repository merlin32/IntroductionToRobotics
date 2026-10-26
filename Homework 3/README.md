# Homework 3 - Fan Control and Status Panel

## Objective

Design and implement an ESP32-based fan speed controller and status feedback panel that reads analog user input from a potentiometer to regulate output intensity via PWM, while providing real-time visual and acoustic status feedback through non-blocking RGB LED animations and a passive buzzer.

---

## Requirements / Main Features

1. **System Heartbeat Indicator:** The built-in LED continuously blinks using a non-blocking implementation to confirm that the system is powered on and running normally.
2. **Fan Speed Intensity:** An external red LED is mounted on the breadboard to visually indicate the current fan spinning intensity; its brightness is controlled by the ESP32 via PWM signals mapped from the potentiometer's ADC readings.
3. **Fan Speed Control:** Rotating the potentiometer simulates adjusting the fan controller; ADC readings are mapped to the appropriate 8-bit PWM range (`0–255`), where higher readings produce a brighter external LED.
4. **Level Indicator:** A Common-Anode RGB LED indicates the active speed range across three equal thirds of the 12-bit ADC range (`0–4095`):
   - **Low Speed (Lower Third):** Blue
   - **Medium Speed (Middle Third):** Yellow
   - **High Speed (Upper Third):** Red
5. **Sound Notification for High Speed:** A passive buzzer plays a very short notification melody **only once** upon entering the high-speed (upper third) range.
6. **Non-Blocking Execution:** All blinking, fading, transitions, melody playback, and serial output rely strictly on `millis()` timers without blocking the main loop.
7. **Serial Debugging:** Prints the raw ADC reading from the potentiometer, the mapped PWM output value for the external LED, and the current operating level every `200 ms`.

---

## Hardware and Component Details

### Components List

| Quantity | Component | Notes / Value |
| :---: | :--- | :--- |
| 1 | Espressif ESP32 Dev Module | Main microcontroller board |
| 1 | Large Breadboard | Prototyping board with split power rails |
| 1 | RGB LED | Common Anode (Active-LOW, common pin wired to `3.3V`) |
| 1 | Red LED | External fan speed intensity indicator |
| 1 | Potentiometer | $50\text{ k}\Omega$ rotary potentiometer |
| 1 | Passive Buzzer | High-speed alert sound generator |
| 5 | Resistors | $220\ \Omega$ (3 for RGB LED channels, 1 for Red LED, 1 for Buzzer) |

### Pin Assignments

| Component | ESP32 Pin | Direction / Function |
| :--- | :---: | :--- |
| **Built-in LED** | `GPIO2` | Digital Output (System heartbeat) |
| **External Red LED** (fan output indicator) | `GPIO18` | PWM Output (`analogWrite`) |
| **Potentiometer** (speed control) | `GPIO34` | Analog Input (`ADC1`, 12-bit resolution) |
| **RGB LED (Red, Green, Blue)** | `GPIO25`, `GPIO26`, `GPIO27` | Digital / PWM Outputs (Active-LOW) |
| **Passive Buzzer** | `GPIO23` | PWM Tone Output (`tone` on LEDC Channel 15) |

---

## Implementation Plan

### Components Selection

The $220\ \Omega$ current-limiting resistors for the LEDs were selected to keep the current through the external Red LED and each channel of the Common-Anode RGB LED well within safe operating limits for the ESP32 GPIOs. 

Initially, distinct resistor values were calculated based on the theoretical forward voltage of each internal LED of the RGB package and a fixed target current of $15\text{mA}$, but measurements on the physical circuit deviated from the theoretical values. Therefore, uniform $220\ \Omega$ resistors were used to ensure safe current limiting and balanced brightness. 

Another $220\ \Omega$ resistor is mounted in series with the passive buzzer to limit peak current draw from `GPIO23` and attenuate the sound to a comfortable level. For speed control, an available $50\text{ k}\Omega$ potentiometer is wired as a voltage divider between `3.3V` and `GND`, feeding a variable analog voltage (`0V` to `3.3V`) into `GPIO34`.

### Schematics and Physical Implementation

After finalizing the component selection and pin mapping, **Fritzing** was used to design both the breadboard layout and the electrical schematic before assembling the physical circuit.

#### Breadboard Layout
The visual breadboard diagram below illustrates the wiring of the ESP32 Dev Module, Common-Anode RGB LED, external red LED, potentiometer, passive buzzer, and the five $220\ \Omega$ resistors across the breadboard rails:

![Breadboard Visual Schematic](schematics/FanControlSystem_schemVisual.jpg)

#### Electrical Diagram
The electrical schematic below details the exact pin connections, showing the Common-Anode RGB LED tied to `3.3V` (Active-LOW) and the external red LED and passive buzzer referenced to `GND`:

![Electrical Schematic Diagram](schematics/FanControlSystem_schem.jpg)

#### Real-World Implementation
The image below shows the completed physical circuit assembled on the breadboard:

![Real World Implementation](images/RealWorldImplementation.jpg)

### Project Structure

To keep the project modular and easy to maintain, the code is split across dedicated header (`.h`) and source (`.cpp`) files according to functionality:

```text
├── include/
│   ├── RGB_Animations.h   # Declarations for level-specific RGB animations & reset helpers
│   ├── RGB_Transitions.h  # Declarations for non-blocking color transitions between levels
│   ├── melody.h           # Declarations for non-blocking buzzer melody playback
│   └── pitches.h          # Standard musical note frequency definitions (NOTE_C5, etc.)
└── src/
    ├── main.cpp           # Pin setup, ADC reading/smoothing, hysteresis state machine, serial debug
    ├── RGB_Animations.cpp # State machines for Blue (double-blink), Yellow (pulse), and Red animations
    ├── RGB_Transitions.cpp# Smooth PWM cross-fading between Blue <-> Yellow and Yellow <-> Red
    └── melody.cpp         # Non-blocking 5-note melody player triggered on high-speed entry
```

---

## Project Implementation

### Main Features

1. **System Heartbeat (`builtInLed` on `GPIO2`):**
   - Uses a `millis()` timer (`builtInIntervalMS = 300 ms`) in `loop()` to toggle `builtInState` without blocking other tasks.
2. **Fan Speed Reading & External LED PWM (`GPIO34` $\rightarrow$ `GPIO18`):**
   - Configures the ESP32 ADC to 12-bit resolution (`0–4095`). The smoothed reading is mapped to `0–255` via `map()` and written to `externalLED` using `analogWrite()`.
3. **Three-Level Speed Indicator (`selectedLevel` 1, 2, 3):**
   - Divides the 12-bit ADC range into three intervals using `threshold1 = 4095 / 3` (`1365`) and `threshold2 = 2 * 4095 / 3` (`2730`), driving the Common-Anode RGB LED to display **Blue** (Level 1), **Yellow** (`Red + Green`, Level 2), or **Red** (Level 3).
4. **Single-Trigger High-Speed Alert (`inUpperThird` flag):**
   - Tracks whether the system is currently in Level 3 via a boolean flag (`inUpperThird`). When entering Level 3 (`!inUpperThird`), `triggerMelody()` is called once and `inUpperThird` is latched to `true` until the user drops back to a lower level.
5. **Non-Blocking Architecture & Hardware Timer Isolation:**
   - Every periodic task (`builtInLed`, `updateMelody()`, `blueAnimation()`, `yellowAnimation()`, `redAnimation()`, `BYTransition()`, `YRTransition()`, and serial logging) is driven by independent `millis()` timestamps.
   - To prevent ESP32 LEDC timer collisions between `analogWrite()` and `tone()`, `setToneChannel(15)` assigns the buzzer to a separate low-speed LEDC timer group, and `ledcDetach()` releases RGB pins when switching between PWM fading and digital states.
6. **Serial Debugging:**
   - Every `debugOutputMS = 200 ms`, `Serial.printf()` outputs the raw ADC reading, the mapped PWM brightness value, and the active operating level (`low speed`, `medium speed`, or `high speed`) at `115200` baud.

### Additional Features

Several additional features were implemented to improve signal stability and visual/audio feedback:

- **Hysteresis on ADC Thresholds:**
  - Directional hysteresis margins (`hysteresisMarginBY = 100` between Blue and Yellow, `hysteresisMarginYR = 200` between Yellow and Red) require the reading to cross `threshold + margin` when rising and `threshold - margin` when falling. This eliminates rapid flickering caused by ADC noise near the boundaries.
- **Exponential Moving Average (EMA) Potentiometer Smoothing:**
  - Applies a first-order low-pass filter (`smoothedReading = alpha * potentiometerReading + (1.0 - alpha) * smoothedReading` with $\alpha = 0.01$) so the external Red LED brightness transitions smoothly without visible jitter.
- **Smooth Non-Blocking Color Transitions (`RGB_Transitions.cpp`):**
  - **Blue $\leftrightarrow$ Yellow (`BYTransition`):** Cross-fades Blue and Green first (passing through Cyan/Green) before fading Red in/out so all three channels are never active simultaneously (avoiding an unwanted white flash), starting from the exact current Yellow brightness when transitioning down.
  - **Yellow $\leftrightarrow$ Red (`YRTransition`):** Smoothly fades the Green channel off (`Yellow` $\rightarrow$ `Red`) or on (`Red` $\rightarrow$ `Yellow`) while keeping Red active.
- **Non-Blocking Multi-Note Melody (`melody.cpp`):**
  - Plays a 5-note sequence (`NOTE_C5, NOTE_D5, NOTE_E6, NOTE_D5, NOTE_C5`) when entering high speed. `updateMelody()` advances notes using `millis()` with a `10%` inter-note pause before calling `noTone()`.
- **Level-Specific Non-Blocking RGB Animations (`RGB_Animations.cpp`):**
  - Each animation waits for an initial steady-ON delay after a transition completes before starting:
  - **Level 1 (Blue):** Holds steady Blue (`LOW`) for `3000 ms`, then performs a quick double-blink (`200 ms` OFF, `150 ms` ON, `200 ms` OFF) and repeats from the `3000 ms` hold.
  - **Level 2 (Yellow):** Holds steady Yellow (`LOW` on Red and Green) for `2000 ms` upon entering the level, then continuously fades both Red and Green channels in sync (`0` $\leftrightarrow$ `255` in steps of `5` every `40 ms`).
  - **Level 3 (Red):** Runs a 9-step state machine: holds steady Red (`LOW`) for `2000 ms` (`case 1`), fades out from full brightness to OFF (`0` $\rightarrow$ `255` in steps of `5` every `20 ms`, `case 2`), detaches PWM to perform 3 rapid digital blinks (`100 ms` OFF / `150 ms` ON, `case 3`–`8`), fades back in from OFF to full brightness (`255` $\rightarrow$ `0`, `default`), and returns to `case 1` to repeat the cycle.

---

## Video Demonstration

- **YouTube Link:** [Watch Demo Video](https://youtu.be/M22YblzNJ-s)
