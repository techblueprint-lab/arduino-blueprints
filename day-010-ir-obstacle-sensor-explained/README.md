# How an IR Obstacle Sensor Works (FC-51 Infrared Reflection + Arduino)

Ever wondered how a **$1.00 IR Obstacle Sensor** detects your hand or a line-following robot track with invisible light?

This blueprint breaks down the **940 nm IR Emitter + Photodiode + LM393 Comparator** inside the FC-51 module, explains why **matte black & sunlight** trick it, and gives you debounced Arduino code.

## How It Works

1. **Clear LED (IR Emitter):** Shoots invisible **940 nm infrared light** forward.
2. **Black LED (Photodiode):** Measures how much IR light bounces back off an object.
3. **LM393 Comparator + Blue Potentiometer:** Turns the analog reflection into a crisp digital `HIGH` / `LOW` signal (`2 cm – 30 cm` adjustable range).
4. **Active-Low Output:** `OUT` drops **`LOW` (`0V`)** when an obstacle is detected — the opposite of what most beginners expect!

## Two Real-World Limitations to Know

- **Matte black surfaces absorb IR:** A black object reflects very little 940 nm light, which is how **line-following robots** detect black tape on a white floor — and why black obstacles appear much closer (or invisible) to IR!
- **Direct sunlight floods 940 nm:** Sunlight has massive ambient infrared, so unmodulated FC-51 modules work best **indoors**. Outdoors, use **38 kHz modulated IR** or an **HC-SR04 Ultrasonic Sensor**.

## Pin Wiring Table

| FC-51 Pin | Arduino Pin |
| :--- | :---: |
| `VCC` | `5V` (or `3.3V`) |
| `GND` | `GND` |
| `OUT` | `D2` |
| Alert LED (`+` via 220 Ω) | `D5` |
| Active Buzzer (`+`) | `D6` |

## Quick Start

1. Wire the FC-51 module using the table above.
2. Open [`ir_obstacle_alert.ino`](ir_obstacle_alert.ino) in Arduino IDE and upload.
3. Turn the blue potentiometer slowly until the onboard green LED triggers at your desired distance.

---

💻 Follow **`@techblueprint-lab`** for daily practical ML, Arduino & Raspberry Pi builds.
