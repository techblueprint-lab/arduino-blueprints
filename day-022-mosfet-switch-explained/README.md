# MOSFET High-Current Switch Explained (`IRLZ44N`)

Arduino digital pins can only supply **40 mA max** at **5V** — trying to power a 12V DC motor or LED strip directly will fry the microcontroller. A **Logic-Level N-Channel MOSFET** (`IRLZ44N`) lets a 5V Arduino pin silently switch **12V+ / 10A+** loads using voltage instead of current.

## Key Engineering Rules
1. **Logic-Level Gate (`IRLZ44N`, not `IRF540`):** Fully turns on (`R_DS(on)` low) at **5V** from Arduino.
2. **`220Ω` Gate Resistor:** Limits inrush current spike when charging the MOSFET gate capacitance.
3. **`10kΩ` Gate Pull-Down to `GND`:** Keeps the load **OFF** during Arduino boot/reset while pins float.
4. **Flyback Diode (`1N4007`) Across Inductive Loads:** Absorbs reverse voltage spikes when switching DC motors or solenoids OFF.
5. **Common Ground:** Arduino `GND` and 12V power supply `GND` must be tied together.

---
Built by **TechBlueprint Lab** (`@techblueprint-lab`)
