# How a Servo Motor Works (PWM Angle Control + Smooth Arduino Code)

A regular DC motor just spins endlessly. So how does a **$2.00 SG90 Servo Motor** snap to an *exact* angle like `45°`, `90°`, or `180°` and hold it?

This blueprint breaks down the **50 Hz PWM pulse-width signal** + **internal closed-loop potentiometer** inside every servo, and gives you clean, non-blocking Arduino firmware.

## How PWM Angle Control Works (50 Hz / 20 ms Frame)

Every **20 milliseconds (`50 Hz`)**, your Arduino sends a short `HIGH` pulse on the orange/yellow signal wire:

| Pulse Width | Target Angle |
| :---: | :---: |
| **`1.0 ms`** (`1,000 µs`) | **`0°`** |
| **`1.5 ms`** (`1,500 µs`) | **`90°`** (Center) |
| **`2.0 ms`** (`2,000 µs`) | **`180°`** |

Inside the servo, a tiny **control chip** compares that incoming pulse against a **potentiometer** attached to the output gear. If the gear isn't at the target angle yet, it drives the internal DC motor + gearbox until the potentiometer matches — **closed-loop feedback in a $2 package!**

## Two Pro Engineering Rules Included

1. **Non-blocking `millis()` easing:** Beginners use `for (...) { servo.write(a); delay(15); }`, which freezes the entire Arduino during every move. This sketch steps smoothly with `millis()` so sensors and Serial commands stay 100% responsive.
2. **Avoid Arduino brownout resets:** A small SG90 can pull `500–700 mA` when stalled. If you power 2+ servos (or a loaded arm) directly from Arduino's `5V` USB pin, the voltage dips and resets the board. Use an **external 5V supply** with **common `GND`** connected to Arduino.

## Pin Wiring Table

| SG90 Wire Color | Function | Connect To |
| :--- | :--- | :--- |
| **Orange / Yellow** | PWM Signal | Arduino `D9` |
| **Red** | `+5V` Power | External `5V` (or Arduino `5V` for 1 unloaded test) |
| **Brown / Black** | Ground | Common `GND` (Arduino + External `5V` `GND`) |

## Quick Start

1. Wire the SG90 servo using the table above.
2. Open [`servo_pwm_smooth.ino`](servo_pwm_smooth.ino) in Arduino IDE and upload.
3. Open **Serial Monitor (`115200 baud`)** and type any angle `0`–`180`, or watch the smooth auto-sweep!

---

💻 Follow **`@techblueprint-lab`** for daily practical ML, Arduino & Raspberry Pi builds.
