# How an OLED Display Works (SSD1306 I2C 2-Wire Pixels + Arduino)

An LCD needs a glowing backlight behind every pixel. A **$2.50 SSD1306 OLED Display (`128×64`)** has **zero backlight** — every single pixel emits its own light, giving you true black and razor-sharp contrast using **just 2 data wires**!

## Two Pro Arduino Rules Included

1. **Don't forget `display.display()`:** `display.print()` only writes into Arduino's RAM buffer. If you forget `display.display()`, your screen stays completely blank!
2. **Use `F("...")` for text:** A `128×64` pixel buffer uses **`1,024 bytes` (`1 KB`)** — half of an Arduino Uno's `2 KB` SRAM. Wrapping strings in `F("...")` keeps them in Flash so your Uno doesn't crash!

## Pin Wiring Table (Arduino Uno / Nano)

| OLED Pin | Arduino Pin |
| :--- | :---: |
| `VCC` | `5V` (or `3.3V`) |
| `GND` | `GND` |
| `SCL` (Clock) | `A5` |
| `SDA` (Data) | `A4` |

## Quick Start

1. Install **`Adafruit SSD1306`** and **`Adafruit GFX`** in Arduino IDE Library Manager.
2. Wire `SDA → A4`, `SCL → A5`, `VCC → 5V`, `GND → GND`.
3. Upload [`oled_i2c_demo.ino`](oled_i2c_demo.ino)!

---

💻 Follow **`@techblueprint-lab`** for daily practical ML, Arduino & Raspberry Pi builds.
