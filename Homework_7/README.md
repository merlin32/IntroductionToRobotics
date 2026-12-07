# Homework 7 - PvZ Mini (Plants vs. Zombies)

## Game Design

### Concept
**PvZ Mini** is a 2-lane tower defense game inspired by *Plants vs. Zombies*. Players defend their lawn by placing plants while using light, hand proximity, and quick sideways nudges of the board to trigger environmental powers.

### Gameplay
Zombies march from right to left across two lanes toward your house. Each lane has one automatic **Lawn Mower** that clears the entire row on the first breach. Players collect **Sun** to plant **Sunflowers** (generate extra Sun), **Peashooters** (shoot zombies), and **Wall-nuts** (block zombies). The game runs through **5 increasingly difficult waves** of regular and tougher armored zombies. Surviving all waves wins the game; a second breach in a lane without a Lawn Mower ends it, with an option to restart.

### Controls
- **Joystick:** Moves the cursor across the lawn; pressing it plants the selected plant (or starts/restarts the game).
- **Buttons:** Switch to the previous/next plant type, or use the **Shovel** to remove a plant.
- **Light sensor:** Ambient light generates Sun and bright light speeds it up; covering it triggers temporary **Cloud Shade** that slows zombies while pausing Sun, followed by a cooldown.
- **Distance sensor:** Moving a hand close sends a **Wind Gust** that pushes zombies back across both lanes (with a cooldown).
- **Motion sensor:** Once charged by defeating zombies, a quick sideways tap or nudge of the board triggers a **Quake** that damages and briefly stuns all zombies.

### Feedback
- **Visuals:** Custom animated sprites for plants, zombies (including cracked Wall-nuts and breaking armor), Lawn Mowers, and Sun/Cloud icons, plus short messages for waves, victory, and game over.
- **Audio:** Distinct buzzer sounds for planting, errors, switching plants, digging, gaining Sun, zombie hits, special abilities, Lawn Mowers, new waves, win, and loss.

### Screen Layout
*Symbols represent custom sprites (`M` Mower, `S` Sunflower, `P` Peashooter, `W` Wall-nut, `Z` Walker, `C` Armored, `☀` Sun/Cloud; `_` cursor).*

```text
+----------------+
|MSP.W.•..Z..|☀5P|
|MP_...•...C.|W2!|
+----------------+
```

- **Left (12 columns):** 2-lane lawn with Lawn Mowers on the left edge.
- **Right (3 columns):** Weather icon, Sun count, and selected plant on the top row; current wave and ready power-up (`!` Quake / `~` Wind) on the bottom row.

## Gameplay Instructions & Sensor Interactions

### Plants & Economy
- **Sun (`0–9`, starts at `4`):** `+1` passively every `6 s` and `+1` per Sunflower every `7 s`.
- **Peashooter** (`3 Sun`, `3 HP`): Fires peas every `1.8 s` when a zombie is ahead in its lane.
- **Sunflower** (`2 Sun`, `2 HP`): Generates extra Sun.
- **Wall-nut** (`2 Sun`, `8 HP`): Blocks zombies; switches to a cracked sprite at `<= 4 HP`.
- **Zombies:** Walkers (`3 HP`) and Coneheads (`6 HP`, revert to Walkers at `<= 3 HP`) across 5 waves (`4 -> 6 -> 8 -> 10 -> 12` enemies).

### Sensor Powers
- **Photoresistor (Sun & Cloud Shade):** Bright light (`>= ambient + 500`) doubles Sun speed (**Solar Boost**). Covering the sensor (`<= 65%` ambient) activates **Cloud Shade** for up to `5 s` (pauses Sun, slows zombies `50%`, swaps HUD to Cloud), followed by an `8 s` cooldown.
- **Ultrasonic (Blover Wind Gust):** Holding a hand `< 15 cm` (2 consecutive readings) pushes all zombies back `2` tiles with a `~` flash, followed by an `8 s` cooldown.
- **IMU (Cherry Quake):** Charges every `5` kills (`!` in HUD). A sideways board tap (`>= 0.20 g` on X or Y) deals `3` damage, stuns survivors for `1.5 s`, and flashes `*`.

## Additional Features (Bonuses)

- **3 Laboratory Sensors:** Photoresistor, HC-SR04 Ultrasonic, and MPU6050 IMU all actively integrated.
- **Dynamic CGRAM Graphics:** Event-driven 2-frame animations, intact/cracked Wall-nuts, Conehead armor breaks, Sun↔Cloud swap, and Wind/Quake flashes.
- **17 Non-Blocking Sound Effects:** Context-specific LEDC melodies and cues in `sfx.h`.
- **Multicore FreeRTOS + Edge ISR:** 4 tasks split across Core 0 and Core 1 with a `GPIO_INTR_ANYEDGE` ISR for microsecond ultrasonic timing.

## Hardware and Components

### Components List

| Quantity | Component |
| :---: | :--- |
| 1 | Espressif ESP32 Dev Module |
| 1 | Large Breadboard |
| 1 | 16×2 Character LCD (4-bit mode) |
| 1 | Potentiometer (LCD contrast `VO`) |
| 1 | MPU6050 6-Axis IMU (I2C) |
| 1 | HC-SR04 Ultrasonic Sensor |
| 1 | Photoresistor (LDR) |
| 1 | 2-Axis Analog Joystick with Click (`SW`) |
| 3 | Push Buttons (`Prev`, `Next`, `Shovel`) |
| 1 | Passive Buzzer |
| 2 | $220\text{ }\Omega$ Resistors (1× LCD backlight + 1× buzzer) |
| 1 | $10\text{ k}\Omega$ Resistor (photoresistor divider) |
| 2 | $2\text{ k}\Omega$ Resistors (HC-SR04 `ECHO` $5\text{ V} \to 3.0\text{ V}$ divider: $R_1 = 2\text{ k}\Omega$; $R_2 = 2\text{ k}\Omega + 1\text{ k}\Omega$) |
| 1 | $1\text{ k}\Omega$ Resistor (in series with $2\text{ k}\Omega$ for $R_2 = 3\text{ k}\Omega$ on `ECHO` divider) |

### Pinouts

| Signal / Component | Symbol in Code | ESP32 Pin | Configuration / Notes |
| :--- | :--- | :---: | :--- |
| LCD `RS` | `LCD_RS` | `GPIO 33` | `GPIO_MODE_OUTPUT` (`RW` to `GND`) |
| LCD `E` | `LCD_E` | `GPIO 25` | `GPIO_MODE_OUTPUT` |
| LCD `D4`–`D7` | `LCD_DATA[0..3]` | `GPIO 26, 27, 14, 13` | `GPIO_MODE_OUTPUT` (4-bit mode) |
| Joystick `VRX` / `VRY` | `JOY_X` / `JOY_Y_CHANNEL` | `GPIO 35, 34` | `ADC_UNIT_1` (`CH7`, `CH6`, `12-bit`, `3.3 V`) |
| Joystick Click (`SW`) | `JOY_SW_PIN` | `GPIO 32` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| `Prev` / `Next` / `Shovel` | `BTN_PINS[0..2]` | `GPIO 19, 18, 5` | `GPIO_MODE_INPUT` (`PULLUP`, Active `LOW`) |
| Passive Buzzer | `BUZZER_GPIO` | `GPIO 23` | `LEDC_CHANNEL_0` / `LEDC_TIMER_0` ($220\text{ }\Omega$) |
| MPU6050 `SDA` / `SCL` | `IMU_SDA` / `IMU_SCL_PIN` | `GPIO 21, 22` | `I2C_NUM_0` (`100 kHz`, `0x68`) |
| HC-SR04 `TRIG` / `ECHO` | `TRIG_PIN` / `ECHO_PIN` | `GPIO 17, 16` | `OUTPUT` / `INPUT` (`ANYEDGE`, $2\text{ k}\Omega / 3\text{ k}\Omega$ divider) |
| Photoresistor (LDR) | `LDR_CHANNEL` | `GPIO 4` | `ADC_UNIT_2` (`CH0`, `12-bit`, $10\text{ k}\Omega$ divider) |

## Implementation Overview

### Main Implementation Decisions
- **Multicore Task Split:** Core 0 handles background hardware polling (`Button Press` `10 ms`, `IMU` `10 ms`, `Ultrasonic` `100 ms`); Core 1 runs `GameTask` (`20 ms`) owning all game logic, ADC reads (`Joystick`/`LDR`), `buzzer_update()`, and LCD writes — avoiding bus conflicts without mutexes.
- **Ultrasonic Edge ISR (`echo_isr_handler`):** Captures rising/falling timestamps via `esp_timer_get_time()` in `IRAM_ATTR` while `ultrasonic_measure_cm()` yields with `vTaskDelay(1)`, keeping timing accurate under FreeRTOS.
- **Sideways IMU Nudge (`imu_task`):** Triggers on horizontal X/Y deltas (`>= 0.20 g`, `400 ms` lockout) to ignore downward Z-axis button presses and board tilt; fails gracefully if disconnected.
- **Startup Auto-Calibration:** Averages 10 resting samples at boot for joystick center (`joystick_calibrate`) and ambient light (`photoresistor_calibrate`).
- **Flicker-Free LCD & Non-Blocking Audio:** Uses dirty flags (`lawn_dirty`, `hud_dirty`), direct cursor movement (`lcd_set_cursor`), live CGRAM animation updates, and LEDC tick-timed melodies (`buzzer.cpp`).

### Schematics & Circuit Photos

#### Breadboard View
<img src="schematics/PlantsVsZombies_bb.png" alt="Breadboard Wiring" width="600">

#### Circuit Schematic
<img src="schematics/PlantsVsZombies_schem.png" alt="Circuit Schematic" width="600">

#### Assembled Physical Circuit
<img src="images/PhysicalCircuit.jpg" alt="Physical Circuit" width="600">

### Project Structure

```text
Homework_7/
├── include/
│   ├── adc_shared.h     # Shared ADC1/ADC2 oneshot handles
│   ├── buzzer.h         # LEDC buzzer pins, Note struct & playback API
│   ├── game.h           # States, entities, wave table & timing constants
│   ├── imu.h            # MPU6050 I2C registers, ImuData & nudge API
│   ├── joystick.h       # Joystick ADC/SW pins, actions & calibration
│   ├── lcd.h            # 4-bit LCD GPIOs & display/CGRAM API
│   ├── my_timers.h      # LEDC timer & PWM channel setup
│   ├── photoresistor.h  # LDR ADC2 channel, LightState & calibration
│   ├── push_buttons.h   # Button GPIOs, debounce & press flags
│   ├── sfx.h            # 17 Note[] sound effects & jingles
│   ├── sprites.h        # 8 CGRAM slots & 5x8 sprite bitmaps
│   └── ultrasonic.h     # HC-SR04 pins, timeout & task API
├── src/                 # Matching native ESP-IDF .cpp implementations + main.cpp
├── schematics/          # Fritzing project (.fzz), breadboard & schematic diagrams
└── images/              # Photo of the assembled hardware setup
```

## Video Demonstration

- **YouTube Link:** *[[Demo](https://youtu.be/Hf0Prhxbq6Q)]*
