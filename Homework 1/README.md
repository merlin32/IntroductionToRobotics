# Homework 1 - Basic Electrical Circuits

## Objective

This homework focuses on the use of Ohm's Law, Kirchhoff's Voltage Law and Kirchhoff's Current Law and simulation tools like the Falstad Circuit Simulator to design simple circuits and to compare the theoretical values with simulation results.

## Requirement

The task of the homework requires to build 3 circuits using the Falstad Circuit Simulator and to determine certain values as stated below:

1) **Series Circuit (5V DC)**:

    - At least two resistors must be connected in series with an LED;
    - The current through the LED must be within 5 and 20mA;
    - After choosing the resistors such to satisfy the current intensity condition, one must calculate the actual current, the voltage drops and the dissipated power by each resistor;
    - KVL must be verified after determining all the required values.

2) **Parallel Circuit (9V DC)**:
    
    - The circuit must contain at least two branches, each presenting one resistor and one LED;
    - The current through each LED must be within 5 and 20mA;
    - After choosing the resistors such to satisfy the current intensity condition, one must calculate the actual current through each branch, the total current flowing through the circuit and the dissipated power by each resistor;
    - KCL and KVL must verify at the end.

3) **RC Circuit (12V DC)**:

    - The circuit must include a push button, an LED, resistors and two capacitors;
    - Pressing the button charges the capacitors while releasing it discharges them, making the LED fade out;
    - Two configurations will be tested on the same circuit: capacitors in series and capacitors in parallel;
    - For each configuration, the RC time constant must be calculated (&tau;<sub>charge</sub> and &tau;<sub>discharge</sub>);
    - One must choose a voltage threshold and calculate the time needed to reach it for both charging and discharging (stating the initial and the target voltage).


Calculated values must be compared with the simulation values.

## Files

Circuits used during simulations have been saved to the following files:

1) Series(5_V_DC).txt
2) Parallel(9_V_DC).txt
3) RC_Circuit(12_V_DC)_Parallel.txt
4) RC_Circuit(12_V_DC)_Series.txt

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

This value is between 5mA and 20mA, so the chosen resistors meet the requirement Next, the voltage drop across each resistor is found with Ohm's Law (V = I &middot; R):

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

The circuit has been simulated using the Falstad Circuit Simulator. A demo of the simulation is depicted in the [Series Circuit](SeriesCircuit.mp4) video. The table below compares the theoretical values with the values measured in the simulation.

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

With less voltage on the LED, more voltage is left for the resistors, so the current rises by about 7%. The power goes up by about 15% because both the voltage and the current increase together. KVL is still respected in the simulation, since all the voltage drops add up to the 5V given by the source. Overall, the LED current stays within the required 5mA to 20mA range in both cases, and the calculations give a good estimate of the simulated behaviour.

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

The circuit has been simulated using the Falstad Circuit Simulator. A demo of the simulation is depicted in the [Parallel Circuit](ParallelCircuit.mp4) video. The table below compares the theoretical values with the values measured in the simulation.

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

