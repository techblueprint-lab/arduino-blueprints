# How a Rotary Encoder Works (KY-040 Quadrature Pulses + Arduino Interrupts)

A potentiometer stops at `270°`. A **Rotary Encoder** spins **360° endlessly** and still tells your Arduino both **how fast** and **which direction** you turned it!

This blueprint breaks down **90° quadrature phase-shifted pulses (`CLK` & `DT`)** inside a **$1.50 KY-040 Rotary Encoder** and gives you clean interrupt-driven Arduino code.

## How Quadrature Direction Detection Works

Inside the encoder, two contacts (`CLK` and `DT`) sit **90° out of phase**:
- **Turn Clockwise (CW):** `CLK` changes first → `DT != CLK`
- **Turn Counter-Clockwise (CCW):** `DT` changes first → `DT == CLK`

## Two Pro Engineering Rules Included

1. **Use `attachInterrupt()` on Pin `D2`:** Polling `digitalRead()` inside `loop()` drops clicks whenever you spin the knob fast or run other code.
2. **Add a `5 ms` contact debounce:** Mechanical switches bounce for `1–3 ms`, causing +2/+3 jumps per click without a debounce check.

## Pin Wiring Table

| KY-040 Pin | Arduino Pin |
| :--- | :---: |
| `VCC` (`+`) | `5V` |
| `GND` | `GND` |
| `CLK` (Channel A) | `D2` (Interrupt!) |
| `DT` (Channel B) | `D3` |
| `SW` (Push Button) | `D4` |

## Quick Start

1. Wire the KY-040 module using the table above.
2. Open [`rotary_encoder_interrupt.ino`](rotary_encoder_interrupt.ino) in Arduino IDE and upload.
3. Open **Serial Monitor (`115200 baud`)** and twist the knob left/right or press to reset!

---

💻 Follow **`@techblueprint-lab`** for daily practical ML, Arduino & Raspberry Pi builds.
