# Smart Gas & Smoke Alarm Prototype (~$9 Build)

A practical Arduino Uno + MQ-2 Gas/Smoke Sensor alarm prototype with 20-second heater warmup calibration, hysteresis thresholding, and a 30-second buzzer mute button.

## Parts List
| Component | Qty | Notes |
|---|---|---|
| Arduino Uno | 1 | Main microcontroller |
| MQ-2 Gas & Smoke Sensor | 1 | Analog `A0` + `5V` heater rail |
| Active Buzzer | 1 | Pin `D8` alarm tone |
| Green & Red LEDs + 220Ω Resistors | 2 | Safe (`D4`) / Alarm (`D5`) status |
| Tactile Pushbutton | 1 | Pin `D2` (`INPUT_PULLUP`) 30s mute |

## Engineering Guardrails
1. **20-Second Warmup + Clean-Air Baseline:** Prevents false alarms while the MQ-2 heater warms up and adapts to ambient room air.
2. **Hysteresis Band (`+140` ON / `+80` OFF):** Stops buzzer chatter near the trigger threshold.
3. **30-Second Safe Mute:** Pressing `D2` silences the buzzer for 30s while keeping the Red LED flashing as a visual warning.
