# How a Stepper Motor Works (28BYJ-48 + ULN2003 + Half-Step Arduino Code)

A regular DC motor spins freely, and a hobby servo stops at `180°`. So how do **3D printers, CNC machines, and camera sliders** rotate a full `360°` while locking to **`0.088°` precision**?

This blueprint breaks down **4-coil electromagnetic stepping** inside a **$2.50 28BYJ-48 Stepper Motor** and gives you clean **8-step Half-Step** Arduino firmware.

## How Stepping Works

1. Inside the stepper, **4 stator coils (`A, B, C, D`)** surround a toothed magnetic rotor.
2. Energizing one coil pulls the nearest rotor tooth into alignment — **no position sensor needed** (open-loop step counting!).
3. Using the **8-step Half-Step sequence** (`A → AB → B → BC → C → CD → D → DA`) + the internal `1:64` gearbox gives **`4,096` steps per full `360°` revolution** (`0.088°` per step!).

## Two Pro Engineering Rules Included

1. **NEVER plug a stepper directly into Arduino pins:** Stepper coils draw `200–400 mA` and kick back inductive voltage spikes that can fry your microcontroller. Always use a **ULN2003** (or **A4988**) driver + external `5V` supply with common `GND`.
2. **Release coils when idle (`releaseCoils()`):** Leaving coils energized while stationary wastes power and makes the motor run hot.

## Pin Wiring Table

| ULN2003 Driver Pin | Arduino Pin |
| :--- | :---: |
| `IN1` | `D8` |
| `IN2` | `D9` |
| `IN3` | `D10` |
| `IN4` | `D11` |
| `5V-12V (+)` | External `5V` |
| `(-)` | Common `GND` (Arduino + External `5V`) |

## Quick Start

1. Wire the 28BYJ-48 + ULN2003 board using the table above.
2. Open [`stepper_28byj48_halfstep.ino`](stepper_28byj48_halfstep.ino) in Arduino IDE and upload.
3. Watch the smooth `+360°` and `-180°` half-step rotation!

---

💻 Follow **`@techblueprint-lab`** for daily practical ML, Arduino & Raspberry Pi builds.
