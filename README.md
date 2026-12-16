# TechBlueprint — Arduino & ESP32 Blueprints (`@techblueprint-lab`)

Hands-on Arduino & ESP32 prototyping blueprints with clean `.ino` firmware, parts lists (BOM), pin wiring tables, and real hardware engineering guardrails.

## Published Arduino Blueprints

| Day | Project | Key Engineering Lesson | Est. Cost | Folder |
| :---: | :--- | :--- | :---: | :--- |
| **002** | **Smart Auto-Watering Greenhouse** | Capacitive vs. resistive sensors, Hysteresis (`35%→55%`) & 10s flood-safety watchdog | ~$14 | [`day-002-smart-greenhouse`](day-002-smart-greenhouse/) |
| **006** | **HC-SR04 Ultrasonic Sensor Explained + Parking Alert** | 40 kHz Time-of-Flight (`÷ 2` round-trip), 30 ms `pulseIn` timeout & 3-sample median filter | ~$7 | [`day-006-ultrasonic-sensor-explained`](day-006-ultrasonic-sensor-explained/) |
| **008** | **SG90 Servo Motor Explained + Smooth PWM** | 50 Hz (`20 ms`) PWM (`1.0–2.0 ms`), closed-loop pot feedback & non-blocking `millis()` easing | ~$2 | [`day-008-servo-motor-pwm-explained`](day-008-servo-motor-pwm-explained/) |
| **010** | **IR Obstacle Sensor Explained (FC-51)** | 940 nm reflection, LM393 comparator, Active-Low `OUT` & 30 ms debounce | ~$1 | [`day-010-ir-obstacle-sensor-explained`](day-010-ir-obstacle-sensor-explained/) |
| **012** | **Stepper Motor Explained (28BYJ-48 + ULN2003)** | 4-coil 8-step Half-Step (`4,096` steps/rev = `0.088°`), driver protection & coil release | ~$2.50 | [`day-012-stepper-motor-explained`](day-012-stepper-motor-explained/) |
| **014** | **Rotary Encoder Explained (KY-040)** | 90° quadrature `CLK`/`DT` pulses, CW vs CCW direction & `attachInterrupt()` + 5 ms debounce | ~$1.50 | [`day-014-rotary-encoder-explained`](day-014-rotary-encoder-explained/) |
| **016** | **5V Relay Module Explained (Optocoupler + Flyback)** | Isolated high-voltage switching (`COM`/`NO`/`NC`), Active-Low & boot-click fix | ~$1.50 | [`day-016-relay-module-explained`](day-016-relay-module-explained/) |
| **018** | **OLED Display Explained (SSD1306 I2C)** | Self-emissive pixels, 2-wire I2C (`A4`/`A5`, `0x3C`), `display.display()` & `F()` RAM guard | ~$2.50 | [`day-018-oled-display-i2c-explained`](day-018-oled-display-i2c-explained/) |
| **020** | **DHT22 Temp & Humidity Sensor Explained** | `±0.5°C` vs DHT11, 1-wire `10kΩ` pull-up (`D2`), 2-second (`0.5 Hz`) polling rule & `isnan()` guard | ~$3.00 | [`day-020-dht22-sensor-explained`](day-020-dht22-sensor-explained/) |
| **022** | **MOSFET High-Current Switch Explained (`IRLZ44N`)** | 5V logic-level gate, `220Ω` inrush resistor, `10kΩ` boot pull-down & `1N4007` flyback diode | ~$1.50 | [`day-022-mosfet-switch-explained`](day-022-mosfet-switch-explained/) |
| **024** | **Smart Parking Gate Prototype** | Full build: HC-SR04 3-sample median filter, SG90 servo gate, LEDs & non-blocking `millis()` auto-close | ~$9.00 | [`day-024-smart-parking-gate-prototype`](day-024-smart-parking-gate-prototype/) |
| **026** | **Touchless Smart Trash Bin Prototype** | Full build: HC-SR04 `<20cm` trigger, SG90 lid servo (`0°→100°`), 3-sample median & hand-clearance guard | ~$8.00 | [`day-026-smart-trash-bin-prototype`](day-026-smart-trash-bin-prototype/) |
| **028** | **Auto Plant Watering Bot Prototype** | Full build: Capacitive soil sensor, Active-Low relay pump, `35%→55%` hysteresis & 10s flood watchdog | ~$10.00 | [`day-028-auto-plant-watering-bot`](day-028-auto-plant-watering-bot/) |
| **030** | **RFID Smart Door Lock Prototype** | Full build: 3.3V RC522 RFID + SG90 servo deadbolt, 4s auto-relock & 3-strike 15s lockout | ~$12.00 | [`day-030-rfid-smart-door-lock`](day-030-rfid-smart-door-lock/) |
| **032** | **Smart Gas & Smoke Alarm Prototype** | Full build: MQ-2 sensor 20s warmup baseline, `+140/+80` hysteresis & 30s mute button | ~$9.00 | [`day-032-mq2-gas-smoke-alarm-bot`](day-032-mq2-gas-smoke-alarm-bot/) |
| **034** | **Laser Tripwire Security Alarm Prototype** | Full build: KY-008 5V laser + LDR auto-baseline at boot & latched intruder alarm + reset | ~$7.00 | [`day-034-laser-tripwire-security-alarm`](day-034-laser-tripwire-security-alarm/) |

## Quick Start

```bash
git clone https://github.com/techblueprint-lab/arduino-blueprints.git
cd arduino-blueprints/day-002-smart-greenhouse
# Open smart_greenhouse.ino in Arduino IDE and install Adafruit DHT library
```

👉 Follow **`@techblueprint-lab`** on YouTube, Facebook, TikTok & LinkedIn for daily tech blueprints!
