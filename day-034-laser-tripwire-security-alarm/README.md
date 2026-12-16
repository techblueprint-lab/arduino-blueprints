# Laser Tripwire Security Alarm Prototype (~$7 Build)

A practical Arduino Uno + KY-008 5V Laser Diode + LDR Photoresistor tripwire security alarm with auto-calibrated laser lock at boot and a latched intruder alarm with manual reset.

## Parts List
| Component | Qty | Notes |
|---|---|---|
| Arduino Uno | 1 | Main microcontroller |
| KY-008 5V Laser Diode | 1 | Pin `D7` (aimed at LDR) |
| LDR Photoresistor + 10kΩ Resistor | 1 | Voltage divider to `A0` |
| Active Buzzer | 1 | Pin `D8` alarm siren |
| Green & Red LEDs + 220Ω Resistors | 2 | Armed (`D4`) / Intruder (`D5`) |
| Reset Pushbutton | 1 | Pin `D2` (`INPUT_PULLUP`) |

## Engineering Guardrails
1. **Auto-Calibrated Laser Lock:** Samples the laser-hit LDR reading at boot and sets the trip threshold to `65%` of that value so room lighting doesn't false-trigger.
2. **Latched Intruder Alarm:** Even if someone runs through the beam in `50 ms`, the siren & Red LED stay latched ON until you press the Reset button (`D2`).
