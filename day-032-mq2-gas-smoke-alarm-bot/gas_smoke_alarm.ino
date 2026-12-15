/*
 * Smart Gas & Smoke Alarm Prototype (~$9 Build)
 * TechBlueprint (@techblueprint-lab)
 *
 * Hardware:
 *   MQ-2 Gas/Smoke Sensor A0 -> Arduino A0 (VCC -> 5V, GND -> GND)
 *   Active Buzzer            -> D8
 *   Green Status LED         -> D4 (via 220 ohm resistor)
 *   Red Alarm LED            -> D5 (via 220 ohm resistor)
 *   Mute Pushbutton          -> D2 (INPUT_PULLUP to GND)
 */

constexpr uint8_t MQ2_PIN    = A0;
constexpr uint8_t BUZZER_PIN = 8;
constexpr uint8_t GREEN_LED  = 4;
constexpr uint8_t RED_LED    = 5;
constexpr uint8_t MUTE_BTN   = 2;

constexpr unsigned long WARMUP_MS = 20000;  // 20s MQ-2 heater warmup
constexpr unsigned long MUTE_MS   = 30000;  // 30s buzzer silence override
constexpr int DELTA_TRIGGER = 140;          // Trigger above baseline + 140
constexpr int DELTA_CLEAR   = 80;           // Hysteresis clear below baseline + 80

int baseline = 0;
bool alarmActive = false;
unsigned long mutedUntil = 0;

int readSmoothedGas() {
  long sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(MQ2_PIN);
    delay(5);
  }
  return sum / 8;
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(MUTE_BTN, INPUT_PULLUP);

  Serial.println("Warming up MQ-2 sensor (20s)...");
  unsigned long t0 = millis();
  while (millis() - t0 < WARMUP_MS) {
    digitalWrite(GREEN_LED, (millis() / 300) % 2);
    delay(50);
  }

  // Calibrate clean-air baseline after heater stabilizes
  baseline = readSmoothedGas();
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  Serial.print("Calibrated Clean-Air Baseline = ");
  Serial.println(baseline);
}

void loop() {
  int gas = readSmoothedGas();
  int triggerAt = baseline + DELTA_TRIGGER;
  int clearAt   = baseline + DELTA_CLEAR;

  // Guardrail 1: Hysteresis band prevents rapid buzzer chatter
  if (!alarmActive && gas >= triggerAt) {
    alarmActive = true;
    Serial.println("GAS / SMOKE DETECTED!");
  } else if (alarmActive && gas <= clearAt) {
    alarmActive = false;
    noTone(BUZZER_PIN);
    Serial.println("Air clear -> Alarm reset");
  }

  // Guardrail 2: 30-second Mute button silences buzzer, keeps Red LED flashing
  if (digitalRead(MUTE_BTN) == LOW && alarmActive) {
    mutedUntil = millis() + MUTE_MS;
    noTone(BUZZER_PIN);
    Serial.println("Buzzer muted for 30s (LED stays active)");
  }

  if (alarmActive) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, (millis() / 150) % 2);
    if (millis() >= mutedUntil) {
      tone(BUZZER_PIN, 2200, 120);
    }
  } else {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  }

  delay(100);
}
