# RFID Smart Door Lock Prototype (~$12 Build)

A practical Arduino Uno + RC522 RFID + SG90 Servo deadbolt prototype with 3.3V power protection, 4-second auto-relock, and a 3-strike 15-second security lockout.

## Parts List
| Component | Qty | Notes |
|---|---|---|
| Arduino Uno | 1 | Main microcontroller |
| MFRC522 RFID Reader + Tag | 1 | **3.3V ONLY** (5V will damage it) |
| SG90 Micro Servo | 1 | Drives deadbolt (`0°` locked, `90°` unlocked) |
| Green & Red LEDs + 220Ω Resistors | 2 | Access / Lockout status |
| Active/Passive Buzzer | 1 | Audio feedback & alarm |

## Wiring Pinout
| Module Pin | Arduino Pin | Notes |
|---|---|---|
| RC522 `VCC` | `3.3V` | Never connect to `5V` |
| RC522 `GND` | `GND` | Common ground |
| RC522 `SDA` / `SS` | `D10` | SPI Chip Select |
| RC522 `SCK` | `D13` | SPI Clock |
| RC522 `MOSI` | `D11` | SPI Master Out |
| RC522 `MISO` | `D12` | SPI Master In |
| RC522 `RST` | `D9` | Reset |
| SG90 Servo Signal | `D6` | Power servo from `5V` |
| Green / Red LED | `D4` / `D5` | Via `220Ω` resistors |
| Buzzer | `D3` | Tone output |

## Engineering Guardrails
1. **3.3V Power Isolation:** RC522 VCC goes strictly to `3.3V`.
2. **4-Second Auto-Relock:** Door automatically returns to `0°` locked state after `4000 ms`.
3. **3-Strike Lockout:** Three consecutive unauthorized scans trigger a `15000 ms` lockout with flashing Red LED.
