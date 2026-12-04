# DHT22 Temperature & Humidity Sensor Explained

Learn how the **DHT22 (AM2302)** digital sensor works with Arduino Uno:
- **DHT22 vs DHT11:** `±0.5°C` accuracy, `-40°C to +80°C` range, and `0–100%` humidity.
- **1-Wire Digital Bus:** Connect `DATA` to `D2` with a **10kΩ pull-up resistor** to `5V` (or use a 3-pin breakout module with the resistor built in).
- **The 2-Second Rule:** DHT22 can only be polled once every **2,000 ms** (`0.5 Hz`). Reading faster returns `NaN`.
- **Error Guard:** Always check `isnan(humidity) || isnan(tempC)` before printing or triggering relays.

## Wiring
| DHT22 Pin | Arduino Uno | Notes |
|---|---|---|
| VCC (1) | `5V` | `3.3V–5V` supported |
| DATA (2) | `D2` | Add `10kΩ` pull-up to `5V` |
| NC (3) | — | Not connected (4-pin bare sensor) |
| GND (4) | `GND` | Common ground |

---
Built by **TechBlueprint Lab** (`@techblueprint-lab`)
