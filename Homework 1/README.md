# Homework 1 - Basic Electrical Circuits

## Objective

This homework focuses on the use of Ohm's Law, Kirchhoff's Voltage Law and Kirchhoff's Current Law and simulation tools like the Falstad Circuit Simulator to design simple circuits and to compare the theoretical values with simulation results.

## Requirement

The task of the homework is to build 3 circuits using the Falstad Circuit Simulator and to determine certain values as stated below:

1) **Series Circuit (5V DC)**:

    - At least two resistors must be connected in series with an LED;
    - The current through the LED must be within 5 and 20mA;
    - After choosing the resistors so as to satisfy the current intensity condition, one must calculate the actual current, the voltage drops and the power dissipated by each resistor;
    - KVL must be verified after determining all the required values.

2) **Parallel Circuit (9V DC)**:
    
    - The circuit must contain at least two branches, each presenting one resistor and one LED;
    - The current through each LED must be within 5 and 20mA;
    - After choosing the resistors so as to satisfy the current intensity condition, one must calculate the actual current through each branch, the total current flowing through the circuit and the power dissipated by each resistor;
    - KCL and KVL must be verified at the end.

3) **RC Circuit (12V DC)**:

    - The circuit must include a push button, an LED, resistors and two capacitors;
    - Pressing the button charges the capacitors while releasing it discharges them, making the LED fade out;
    - Two configurations will be tested on the same circuit: capacitors in series and capacitors in parallel;
    - For each configuration, the RC time constant must be calculated (&tau;<sub>charge</sub> and &tau;<sub>discharge</sub>);
    - One must choose a voltage threshold and calculate the time needed to reach it for both charging and discharging (stating the initial and the target voltage).


Calculated values must be compared with the simulation values.

## Files

Circuits used during simulations have been saved to the following files within the Circuits folder:

1) [Series(5_V_DC).txt](Circuits/Series(5_V_DC).txt)
2) [Parallel(9_V_DC).txt](Circuits/Parallel(9_V_DC).txt)
3) [RC_Circuit(12_V_DC)_Parallel.txt](Circuits/RC_Circuit(12_V_DC)_Parallel.txt)
4) [RC_Circuit(12_V_DC)_Series.txt](Circuits/RC_Circuit(12_V_DC)_Series.txt)
5) [Bonus.txt](Circuits/Bonus.txt)

## Calculating values and performing simulations

For each circuit the value for each component has been manually calculated. The Falstad Circuit Simulations have been done afterwards.

### Series Circuit (5V DC)

The first circuit is made of a 5V DC source, three resistors and a red LED, all connected in series. Because there is only one path, the same current flows through every component. The values chosen for each component are listed in the table below:

| Component | Symbol | Value |
|---|---|---|
| DC voltage source | V<sub>in</sub> | 5 V |
| Resistor 1 | R<sub>1</sub> | 100 &Omega; |
| Resistor 2 | R<sub>2</sub> | 200 &Omega; |
| Resistor 3 | R<sub>3</sub> | 30 &Omega; |
| Red LED (forward voltage) | V<sub>drop</sub> | 2 V |

The forward voltage of the LED was chosen using the [WP7113SRD LED datasheet](https://cdn-shop.adafruit.com/datasheets/WP7113SRD-D.pdf).

#### Theoretical calculations

The resistors are in series, so their total resistance is the sum of their values:

$$R_{total} = R_1 + R_2 + R_3 = 100\Omega + 200\Omega + 30\Omega = 330\ \Omega$$

The LED takes 2V from the source, so the remaining 3V is shared by the three resistors. Using Ohm's Law, the current flowing through the circuit is:

$$I = \frac{V_{in} - V_{drop}}{R_{total}} = \frac{5\text{V} - 2\text{V}}{330\Omega} \approx 9.09\ \text{mA}$$

This value is between 5mA and 20mA, so the chosen resistors meet the requirement. Next, the voltage drop across each resistor is found with Ohm's Law (V = I &middot; R):

$$V_1 = I \cdot R_1 = 9.09 \cdot 10^{-3}\ \text{A} \cdot 100\ \Omega \approx 0.91\ \text{V}$$

$$V_2 = I \cdot R_2 = 9.09 \cdot 10^{-3}\ \text{A} \cdot 200\ \Omega \approx 1.82\ \text{V}$$

$$V_3 = I \cdot R_3 = 9.09 \cdot 10^{-3}\ \text{A} \cdot 30\ \Omega \approx 0.27\ \text{V}$$

The power dissipated by each resistor is found by multiplying its voltage drop by the current (P = V &middot; I):

$$P_1 = V_1 \cdot I = 0.91\ \text{V} \cdot 9.09 \cdot 10^{-3}\ \text{A} \approx 8.27\ \text{mW}$$

$$P_2 = V_2 \cdot I = 1.82\ \text{V} \cdot 9.09 \cdot 10^{-3}\ \text{A} \approx 16.54\ \text{mW}$$

$$P_3 = V_3 \cdot I = 0.27\ \text{V} \cdot 9.09 \cdot 10^{-3}\ \text{A} \approx 2.45\ \text{mW}$$

Finally, Kirchhoff's Voltage Law says that around a closed loop, the voltage given by the source must equal the sum of all the voltage drops:

$$V_{in} - V_1 - V_2 - V_3 - V_{drop} = 5\ \text{V} - 0.91\ \text{V} - 1.82\ \text{V} - 0.27\ \text{V} - 2\ \text{V} = 0\ \text{V}$$

The result is 0V, so KVL holds and the calculations are consistent.

#### Simulation and comparison

The circuit has been simulated using the Falstad Circuit Simulator. A demo of the simulation is depicted in the [Series Circuit](https://youtu.be/-LFA2qje3lo) video.

![Series Circuit (5V DC)](<Screenshots/1)Series(5V_DC)/SeriesCircuit_5V.png>)

The table below compares the theoretical values with the values measured in the simulation.

| Quantity | Theoretical | Simulation | Difference |
|---|---|---|---|
| I | 9.09 mA | 9.75 mA | +7.26% |
| V<sub>1</sub> | 0.91 V | 0.98 V | +7.69% |
| V<sub>2</sub> | 1.82 V | 1.95 V | +7.14% |
| V<sub>3</sub> | 0.27 V | 0.29 V | +7.41% |
| P<sub>1</sub> | 8.27 mW | 9.51 mW | +14.99% |
| P<sub>2</sub> | 16.54 mW | 19.02 mW | +14.99% |
| P<sub>3</sub> | 2.45 mW | 2.85 mW | +16.33% |

The simulated values are slightly higher than the calculated ones, the reason being the LED. In the calculations its voltage drop was fixed at 2V, but the simulator uses its own LED model, which takes a bit less voltage at this current. The simulation values show how much voltage the LED actually takes:

$$V_{drop} = V_{in} - V_1 - V_2 - V_3 = 5\ \text{V} - 0.98\ \text{V} - 1.95\ \text{V} - 0.29\ \text{V} \approx 1.78\ \text{V}$$

With less voltage on the LED, more voltage is left for the resistors, so the current rises by about 7%. The power goes up by about 15% because both the voltage and the current increase together. KVL is still respected in the simulation, since all the voltage drops add up to the 5V given by the source. Overall, the LED current stays within the required 5mA to 20mA range in both cases, and the calculations give a good estimate of the simulated behavior.

### Parallel Circuit (9V DC)

The second circuit consists of a 9V DC source connected to three parallel branches. Each branch contains one resistor in series with a red LED. Because the branches are in parallel, each branch receives the full 9V from the source. The values chosen for each component are listed in the table below:

| Component | Symbol | Value |
|---|---|---|
| DC voltage source | V<sub>in</sub> | 9 V |
| Resistor 1 (Branch 1) | R<sub>1</sub> | 510 &Omega; |
| Resistor 2 (Branch 2) | R<sub>2</sub> | 390 &Omega; |
| Resistor 3 (Branch 3) | R<sub>3</sub> | 750 &Omega; |
| Red LED (forward voltage) | V<sub>drop</sub> | 2 V |

The same red LED model is used in all three branches, with the forward voltage taken from the [WP7113SRD LED datasheet](https://cdn-shop.adafruit.com/datasheets/WP7113SRD-D.pdf).

#### Theoretical calculations

In each parallel branch, the LED takes 2V from the 9V source, leaving 7V across the resistor. Using Ohm's Law, the current flowing through each branch is:

$$I_1 = \frac{V_{in} - V_{drop}}{R_1} = \frac{9\ \text{V} - 2\ \text{V}}{510\ \Omega} \approx 13.73\ \text{mA}$$

$$I_2 = \frac{V_{in} - V_{drop}}{R_2} = \frac{9\ \text{V} - 2\ \text{V}}{390\ \Omega} \approx 17.95\ \text{mA}$$

$$I_3 = \frac{V_{in} - V_{drop}}{R_3} = \frac{9\ \text{V} - 2\ \text{V}}{750\ \Omega} \approx 9.33\ \text{mA}$$

All three branch currents are between 5mA and 20mA, so the chosen resistors satisfy the requirement for every LED. Next, the total current flowing through the circuit is the sum of the three branch currents:

$$I = I_1 + I_2 + I_3 = 13.73\ \text{mA} + 17.95\ \text{mA} + 9.33\ \text{mA} = 41.01\ \text{mA}$$

The power dissipated by each resistor is found by multiplying its voltage drop ($V = 9\ \text{V} - 2\ \text{V} = 7\ \text{V}$) by the current in its branch (P = V &middot; I):

$$P_1 = V_1 \cdot I_1 = 7\ \text{V} \cdot 13.73 \cdot 10^{-3}\ \text{A} \approx 96.11\ \text{mW}$$

$$P_2 = V_2 \cdot I_2 = 7\ \text{V} \cdot 17.95 \cdot 10^{-3}\ \text{A} \approx 125.65\ \text{mW}$$

$$P_3 = V_3 \cdot I_3 = 7\ \text{V} \cdot 9.33 \cdot 10^{-3}\ \text{A} \approx 65.31\ \text{mW}$$

Finally, both Kirchhoff's laws are verified. According to Kirchhoff's Voltage Law, around each branch loop the source voltage must equal the sum of the voltage drops across the resistor ($V_k = I_k \cdot R_k$) and the LED:

$$V_{in} - I_1 \cdot R_1 - V_{drop} = 9\ \text{V} - 13.73 \cdot 10^{-3}\ \text{A} \cdot 510\ \Omega - 2\ \text{V} \approx 9\ \text{V} - 7\ \text{V} - 2\ \text{V} = 0\ \text{V}$$

$$V_{in} - I_2 \cdot R_2 - V_{drop} = 9\ \text{V} - 17.95 \cdot 10^{-3}\ \text{A} \cdot 390\ \Omega - 2\ \text{V} \approx 9\ \text{V} - 7\ \text{V} - 2\ \text{V} = 0\ \text{V}$$

$$V_{in} - I_3 \cdot R_3 - V_{drop} = 9\ \text{V} - 9.33 \cdot 10^{-3}\ \text{A} \cdot 750\ \Omega - 2\ \text{V} \approx 9\ \text{V} - 7\ \text{V} - 2\ \text{V} = 0\ \text{V}$$

According to Kirchhoff's Current Law, the total current leaving the source equals the sum of the currents entering the three parallel branches:

$$I - I_1 - I_2 - I_3 = 41.01\ \text{mA} - 13.73\ \text{mA} - 17.95\ \text{mA} - 9.33\ \text{mA} = 0\ \text{mA}$$

All results are zero, confirming that KVL and KCL hold.

#### Simulation and comparison

The circuit has been simulated using the Falstad Circuit Simulator. A demo of the simulation is depicted in the [Parallel Circuit](https://www.youtube.com/watch?v=uT1fqK_gLgA) video.

![Parallel Circuit (9V DC)](<Screenshots/2)Parallel(9V_DC)/ParallelCircuit_9V.png>)

The table below compares the theoretical values with the values measured in the simulation.

| Quantity | Theoretical | Simulation | Difference |
|---|---|---|---|
| I<sub>1</sub> | 13.73 mA | 14.08 mA | +2.55% |
| I<sub>2</sub> | 17.95 mA | 18.35 mA | +2.23% |
| I<sub>3</sub> | 9.33 mA | 9.63 mA | +3.22% |
| I | 41.01 mA | 42.06 mA | +2.56% |
| P<sub>1</sub> | 96.11 mW | 101.15 mW | +5.24% |
| P<sub>2</sub> | 125.65 mW | 131.33 mW | +4.52% |
| P<sub>3</sub> | 65.31 mW | 69.49 mW | +6.40% |

As in the series circuit, the simulated values are slightly higher than the theoretical ones because the simulator's LED model has a forward voltage slightly below 2V (around 1.78V to 1.84V across the three branches). This leaves slightly more than 7V across each resistor, increasing the branch currents by about 2% to 3% and the dissipated powers by about 5% to 6%. Both KVL and KCL are respected in the simulation, as the branch currents add up to the total current of 42.06mA. Overall, the current through each LED remains well within the required 5mA to 20mA range, and the theoretical calculations closely match the simulation results.

### RC Circuit (12V DC)

The third circuit is powered by a 12V DC source and includes a push button (simulated with a switch in the Falstad Circuit Simulator), three resistors, a red LED and two capacitors. Resistor R<sub>1</sub> and resistor R<sub>2</sub> are connected in parallel on the charging/discharging path of the capacitors, while resistor R<sub>3</sub> is connected in series with the LED on a parallel branch. The values chosen for each component are listed in the table below:

| Component | Symbol | Value |
|---|---|---|
| DC voltage source | V<sub>in</sub> | 12 V |
| Resistor 1 | R<sub>1</sub> | 470 &Omega; |
| Resistor 2 | R<sub>2</sub> | 470 &Omega; |
| Resistor 3 (in series with the LED) | R<sub>3</sub> | 1 k&Omega; |
| Capacitor 1 | C<sub>1</sub> | 120 &mu;F |
| Capacitor 2 | C<sub>2</sub> | 120 &mu;F |
| Red LED (forward voltage) | V<sub>drop</sub> | 2 V |

Two configurations are tested on the same circuit: one with the two capacitors connected in parallel ([RC_Circuit(12_V_DC)_Parallel.txt](Circuits/RC_Circuit(12_V_DC)_Parallel.txt)) and one with the two capacitors connected in series ([RC_Circuit(12_V_DC)_Series.txt](Circuits/RC_Circuit(12_V_DC)_Series.txt)). The simulations can be seen in the [RC Circuit - Parallel Configuration](https://youtu.be/VyqD4ifC7J4) and [RC Circuit - Series Configuration](https://youtu.be/V6a-8Sy56IQ) videos.

When the switch is closed, current flows from the 12V source to charge the capacitors while turning on the LED. When the switch is opened, the source is disconnected and the capacitors discharge through the resistors and the LED, making the LED gradually fade out. Comparing the two videos, it is immediately visible that in the series configuration the capacitors charge much faster when the switch is closed and discharge much faster when the switch is opened (the LED fades out in a noticeably shorter time) compared to the parallel configuration, because connecting the capacitors in series yields a lower total capacitance and therefore stores less charge.

#### Theoretical calculations

**1. Equivalent resistances and capacitances**

When the switch is closed (charging), current flows from the 12V source into the capacitors through the parallel group formed by R<sub>1</sub> and R<sub>2</sub>. Since the two resistors are equal ($R_1 = R_2 = 470\ \Omega$), the equivalent resistance is found simply by dividing the resistance value by 2:

$$R_{charge} = \frac{R_1}{2} = \frac{470\ \Omega}{2} = 235\ \Omega$$

When the switch is opened (discharging), the capacitors discharge through the same parallel resistor group ($R_{charge}$) in series with R<sub>3</sub> and the LED:

$$R_{discharge} = R_{charge} + R_3 = 235\ \Omega + 1000\ \Omega = 1235\ \Omega$$

For the **parallel configuration**, the equivalent capacitance is the sum of the two capacitances:

$$C_{eq,\ parallel} = C_1 + C_2 = 120\ \mu\text{F} + 120\ \mu\text{F} = 240\ \mu\text{F}$$

For the **series configuration**, since the two capacitors have equal values ($C_1 = C_2 = 120\ \mu\text{F}$), the equivalent capacitance is found simply by dividing the capacitance value by 2:

$$C_{eq,\ series} = \frac{C_1}{2} = \frac{120\ \mu\text{F}}{2} = 60\ \mu\text{F}$$

**2. RC time constants ($\tau_{charge}$ and $\tau_{discharge}$)**

Using $\tau = R \cdot C_{eq}$, the time constants for each configuration are:

- **Parallel configuration:**

$$\tau_{charge,\ parallel} = R_{charge} \cdot C_{eq,\ parallel} = 235\ \Omega \cdot 240 \cdot 10^{-6}\ \text{F} = 56.4\ \text{ms}$$

$$\tau_{discharge,\ parallel} = R_{discharge} \cdot C_{eq,\ parallel} = 1235\ \Omega \cdot 240 \cdot 10^{-6}\ \text{F} = 296.4\ \text{ms}$$

- **Series configuration:**

$$\tau_{charge,\ series} = R_{charge} \cdot C_{eq,\ series} = 235\ \Omega \cdot 60 \cdot 10^{-6}\ \text{F} = 14.1\ \text{ms}$$

$$\tau_{discharge,\ series} = R_{discharge} \cdot C_{eq,\ series} = 1235\ \Omega \cdot 60 \cdot 10^{-6}\ \text{F} = 74.1\ \text{ms}$$

**3. Voltage thresholds and time to reach $2\tau$**

The **$2\tau$ voltage threshold** has been selected for both charging and discharging:

- **Charging ($t = 2\tau_{charge}$):**
  - **Initial voltage:** $V_{initial} = 0\ \text{V}$
  - At $t = 2\tau$, the capacitors charge to $86.5\%$ of the source voltage ($V_{in} = 12\ \text{V}$):

$$V_{target,\ charge} = V_{in} \cdot 86.5\% = 12\ \text{V} \cdot 0.865 = 10.38\ \text{V}$$

- **Discharging ($t = 2\tau_{discharge}$):**
  - **Initial voltage:** $V_{initial} = 12\ \text{V}$
  - During discharging, the current flows through the LED as well, so the capacitors discharge down to the LED forward voltage ($V_{drop} = 2\ \text{V}$). Thus, the $2\tau$ percentage ($13.5\%$ remaining) is calculated from the effective voltage difference $V_{in} - V_{drop} = 12\ \text{V} - 2\ \text{V} = 10\ \text{V}$, and then the 2V forward voltage of the LED is added back:

$$V_{target,\ discharge} = (V_{in} - V_{drop}) \cdot 13.5\% + V_{drop} = 10\ \text{V} \cdot 0.135 + 2\ \text{V} = 1.35\ \text{V} + 2\ \text{V} = 3.35\ \text{V}$$

The theoretical times $t = 2\tau$ needed to reach these target voltages are:

- **Parallel configuration:**

$$t_{charge,\ parallel} = 2 \cdot \tau_{charge,\ parallel} = 2 \cdot 56.4\ \text{ms} = 112.8\ \text{ms}$$

$$t_{discharge,\ parallel} = 2 \cdot \tau_{discharge,\ parallel} = 2 \cdot 296.4\ \text{ms} = 592.8\ \text{ms}$$

- **Series configuration:**

$$t_{charge,\ series} = 2 \cdot \tau_{charge,\ series} = 2 \cdot 14.1\ \text{ms} = 28.2\ \text{ms}$$

$$t_{discharge,\ series} = 2 \cdot \tau_{discharge,\ series} = 2 \cdot 74.1\ \text{ms} = 148.2\ \text{ms}$$

#### Simulation and comparison

Both configurations were simulated in the Falstad Circuit Simulator, and the scope was used to measure the time needed to reach the $2\tau$ target voltages during charging ($10.38\ \text{V}$) and discharging ($3.35\ \text{V}$).

Below, the first image presents the parallel configuration, whereas the second image presents the series configuration implemented for this exercise.

![RC Circuit - Parallel Configuration](<Screenshots/3)RC_Circuit(12V_DC)/ParallelConfig/RC_ParallelConfig.png>)

![RC Circuit - Series Configuration](<Screenshots/3)RC_Circuit(12V_DC)/SeriesConfig/RC_SeriesConfig.png>)

**1. Parallel Configuration Measurements**

- **Charging:** Starting from $0\ \text{V}$ at $t = 0\ \text{ms}$, the voltage reaches $10.353\ \text{V}$ at **$109.5\ \text{ms}$**.

![Parallel Charging Time](<Screenshots/3)RC_Circuit(12V_DC)/ParallelConfig/ParallelChargeTime.png>)

- **Discharging:** The switch is opened at $t_1 = 610.6\ \text{ms}$ when the capacitor voltage is $12\ \text{V}$, and the voltage drops to $3.328\ \text{V}$ at $t_2 = 1.151\ \text{s}$ ($1151\ \text{ms}$):

$$t_{discharge,\ parallel\ (sim)} = 1151\ \text{ms} - 610.6\ \text{ms} = 540.4\ \text{ms}$$

![Parallel Time Before Discharge](<Screenshots/3)RC_Circuit(12V_DC)/ParallelConfig/TimeBeforeDischarge.png>)

![Parallel Time After Discharge](<Screenshots/3)RC_Circuit(12V_DC)/ParallelConfig/TimeAfterDischarge.png>)

**2. Series Configuration Measurements**

- **Charging:** Starting from $0\ \text{V}$ at $t = 0\ \text{ms}$, the voltage reaches $10.396\ \text{V}$ at **$28.05\ \text{ms}$**.

![Series Charging Time](<Screenshots/3)RC_Circuit(12V_DC)/SeriesConfig/SeriesChargeTime.png>)

- **Discharging:** The switch is opened at $t_1 = 176.5\ \text{ms}$ when the capacitor voltage is $12\ \text{V}$, and the voltage drops to $3.352\ \text{V}$ at $t_2 = 310.5\ \text{ms}$:

$$t_{discharge,\ series\ (sim)} = 310.5\ \text{ms} - 176.5\ \text{ms} = 134\ \text{ms}$$

![Series Time Before Discharge](<Screenshots/3)RC_Circuit(12V_DC)/SeriesConfig/TimeBeforeDischargeSeries.png>)

![Series Time After Discharge](<Screenshots/3)RC_Circuit(12V_DC)/SeriesConfig/TimeAfterDischargeSeries.png>)

**3. Comparison Summary**

| Configuration | Phase | Initial Voltage | Target Voltage (Theoretical / Sim) | Theoretical Time ($2\tau$) | Simulation Time | Difference |
|---|---|---|---|---|---|---|
| **Parallel** ($C_{eq} = 240\ \mu\text{F}$) | Charging | 0 V | 10.38 V / 10.353 V | 112.8 ms | 109.5 ms | -2.93% |
| **Parallel** ($C_{eq} = 240\ \mu\text{F}$) | Discharging | 12 V | 3.35 V / 3.328 V | 592.8 ms | 540.4 ms | -8.84% |
| **Series** ($C_{eq} = 60\ \mu\text{F}$) | Charging | 0 V | 10.38 V / 10.396 V | 28.2 ms | 28.05 ms | -0.53% |
| **Series** ($C_{eq} = 60\ \mu\text{F}$) | Discharging | 12 V | 3.35 V / 3.352 V | 148.2 ms | 134 ms | -9.58% |

During charging, the simulated times closely match the theoretical predictions (within 0.5% to 3%), as the charging path only goes through the voltage source, the switch and the two resistors R<sub>1</sub> and R<sub>2</sub>; the small difference comes from the resolution of the oscilloscope cursor in Falstad (e.g., reading $10.353\ \text{V}$ instead of the exact $10.38\ \text{V}$).

During discharging, the simulated times are about 9% shorter than the theoretical values in both configurations. As seen in the previous sections, the simulator's LED model takes slightly less than $2\ \text{V}$, leaving a larger voltage across the resistors and allowing the capacitors to discharge slightly faster to the $3.35\ \text{V}$ threshold.

### Bonus

As a bonus, to obtain a different behavior on one circuit, the RC series configuration was modified by adding a direct wire between the node right after the switch and the return line connected to the negative terminal of the 12V source ([Bonus.txt](Circuits/Bonus.txt)). This new wire forms a third branch in parallel with both the upper capacitor branch and the lower resistor-LED branch, as shown in the screenshot below:

![Bonus Circuit - Short Circuit](Screenshots/Bonus.png)

When the switch is closed, the circuit is short-circuited through the newly added wire. Since wires in the simulator have negligible resistance ($R_{wire} \approx 0\ \Omega$), the current takes the path of least resistance and flows entirely through this new branch.

Using Ohm's Law, because the added wire has $R_{wire} \approx 0\ \Omega$, the voltage drop across this branch is $V_{wire} = I_{wire} \cdot R_{wire} \approx 0\ \text{V}$. According to Kirchhoff's Voltage Law, parallel branches connected between the same two nodes must have the same voltage drop, which forces the voltage across both the upper capacitor branch and the lower resistor-LED branch to be $0\ \text{V}$ as well.

With $0\ \text{V}$ across the upper and lower branches, Ohm's Law gives no current through the capacitors or the resistors ($I_{cap} = 0\ \text{A}$ and $I_{LED} = 0\ \text{A}$), and the voltage is also below the $2\ \text{V}$ forward threshold needed to turn on the LED. Applying Kirchhoff's Current Law at the node right after the switch confirms that the entire source current flows through the wire branch:

$$I_{total} = I_{wire} + I_{cap} + I_{LED} = I_{wire} + 0\ \text{A} + 0\ \text{A} = I_{wire}$$

As shown in the simulation screenshot, the yellow current indicators circulate exclusively through the source and the middle short-circuit wire, while the capacitor branch and the LED branch remain completely inactive. Consequently, the capacitors never charge when the switch is closed and the LED stays off.

## Conclusion

Across all three circuits—Series (5V DC), Parallel (9V DC) and RC (12V DC)—Ohm's Law, Kirchhoff's Voltage Law, Kirchhoff's Current Law and RC time constant equations provided accurate theoretical predictions for currents, voltage drops, dissipated powers and charging/discharging times. The values measured in the Falstad Circuit Simulator closely matched the manual calculations, with minor differences mainly introduced by the simulator's dynamic LED model having a slightly lower forward voltage than the fixed 2V datasheet approximation.
