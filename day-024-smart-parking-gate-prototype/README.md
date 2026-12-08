# Automated Smart Parking Gate Prototype (Arduino + Ultrasonic + Servo)

A complete, $9 hands-on Arduino prototype that detects an approaching car, opens a servo barrier gate, updates remaining parking spots, and auto-closes safely!

## Bill of Materials (~$9)
- **Arduino Uno**
- **HC-SR04 Ultrasonic Sensor** (`Trig → D6`, `Echo → D7`)
- **SG90 Micro Servo** (`Signal → D9`)
- **Green & Red LEDs** (`D4` / `D5` with `220Ω` resistors)

## Engineering Guardrails Built In
1. **3-Sample Median Filter:** Rejects ultrasonic echo glitches so stray noise never opens the gate.
2. **25 ms `pulseIn` Timeout:** Prevents the loop from freezing when no object is in front of the sensor.
3. **Non-Blocking `millis()` Hold + Clear Check:** Holds the gate open for 3 seconds and waits until `dist > 20 cm` before closing on a car!

---
Built by **TechBlueprint Lab** (`@techblueprint-lab`)
