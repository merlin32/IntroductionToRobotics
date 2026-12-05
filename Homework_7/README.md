# PvZ Mini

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
