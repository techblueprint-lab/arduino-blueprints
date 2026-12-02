# How a 5V Relay Module Works (Optocoupler Isolation + Safe Arduino Switching)

An Arduino pin only outputs **`5V` at `20 mA`** — barely enough for an LED. So how does it safely turn on a **`12V` water pump or a `230V` AC lamp**?

This blueprint breaks down the **Electromagnet + Optocoupler + Flyback Diode** inside a **$1.50 5V Relay Module**, explains **COM / NO / NC** terminals, and gives you boot-safe Arduino firmware.

## Key Parts Inside a Relay Module

1. **Optocoupler:** Uses an internal beam of light to isolate your `5V` Arduino from the high-voltage side.
2. **Electromagnet Coil + Flyback Diode:** `5V` magnetizes a coil that physically pulls a mechanical switch (`click!`). The flyback diode absorbs reverse voltage spikes when the coil turns off.
3. **3 Output Terminals:**
   - **`COM`** (Common): Power wire in.
   - **`NO`** (Normally Open): Disconnected until the relay turns ON (safest default for lamps/pumps!).
   - **`NC`** (Normally Closed): Connected when OFF, opens when ON.

## Pro Arduino Boot-Click Fix

Most optocoupler relay boards are **Active-Low** (`LOW = ON`, `HIGH = OFF`). Always call `digitalWrite(RELAY_PIN, HIGH)` **before** `pinMode(RELAY_PIN, OUTPUT)` in `setup()` so your relay doesn't accidentally flicker ON when Arduino boots!

## Pin Wiring Table

| Relay Module Pin | Arduino Pin |
| :--- | :---: |
| `VCC` | `5V` |
| `GND` | `GND` |
| `IN` | `D7` |

---

💻 Follow **`@techblueprint-lab`** for daily practical ML, Arduino & Raspberry Pi builds.
