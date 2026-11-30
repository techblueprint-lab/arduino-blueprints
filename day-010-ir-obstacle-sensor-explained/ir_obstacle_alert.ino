/*
 * FC-51 IR Obstacle Sensor — Active-Low Detection + Debounced Alert
 * TechBlueprint (@techblueprint-lab)
 *
 * How It Works:
 *   1. Clear IR LED emits invisible 940 nm infrared light.
 *   2. If an object is in front, IR light reflects back into the Black Photodiode.
 *   3. The LM393 comparator compares photodiode voltage against the blue trimmer pot
 *      and outputs LOW (0V) when an obstacle is detected (Active-Low!).
 *
 * Pro Engineering Guardrails Included:
 *   1. Active-Low logic: digitalRead(IR_PIN) == LOW means OBSTACLE!
 *   2. 30 ms software debounce — prevents rapid flicker at the edge of detection range.
 *   3. Note on black surfaces & sunlight: Matte black absorbs 940 nm IR (shortens range),
 *      and direct sunlight contains 940 nm IR (can trigger false positives outdoors).
 */

const uint8_t IR_SENSOR_PIN = 2;
const uint8_t LED_ALERT_PIN = 5;
const uint8_t BUZZER_PIN    = 6;

const unsigned long DEBOUNCE_MS = 30;
int lastStableState = HIGH;
int lastReading     = HIGH;
unsigned long lastChangeMs = 0;

void setup() {
  Serial.begin(115200);
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(LED_ALERT_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("FC-51 IR Obstacle Sensor Ready (@techblueprint-lab)");
}

void loop() {
  int reading = digitalRead(IR_SENSOR_PIN);

  if (reading != lastReading) {
    lastChangeMs = millis();
    lastReading = reading;
  }

  if ((millis() - lastChangeMs) >= DEBOUNCE_MS && reading != lastStableState) {
    lastStableState = reading;

    if (lastStableState == LOW) {
      // Active-LOW: LOW means IR light bounced back -> Obstacle detected!
      digitalWrite(LED_ALERT_PIN, HIGH);
      tone(BUZZER_PIN, 1800, 120);
      Serial.println("OBSTACLE DETECTED! (OUT = LOW)");
    } else {
      digitalWrite(LED_ALERT_PIN, LOW);
      noTone(BUZZER_PIN);
      Serial.println("Path Clear (OUT = HIGH)");
    }
  }
}
