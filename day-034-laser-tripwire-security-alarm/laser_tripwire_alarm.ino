/*
 * Laser Tripwire Security Alarm Prototype (~$7 Build)
 * TechBlueprint (@techblueprint-lab)
 *
 * Hardware:
 *   KY-008 5V Laser Diode    -> D7 (VCC) + GND
 *   LDR Photoresistor + 10k  -> Voltage divider to A0
 *   Active Buzzer            -> D8
 *   Green Armed LED          -> D4 (via 220 ohm)
 *   Red Intruder LED         -> D5 (via 220 ohm)
 *   Reset Pushbutton         -> D2 (INPUT_PULLUP to GND)
 */

constexpr uint8_t LASER_PIN  = 7;
constexpr uint8_t LDR_PIN    = A0;
constexpr uint8_t BUZZER_PIN = 8;
constexpr uint8_t GREEN_LED  = 4;
constexpr uint8_t RED_LED    = 5;
constexpr uint8_t RESET_BTN  = 2;

int tripThreshold = 500;
bool alarmLatched = false;

void setup() {
  Serial.begin(9600);
  pinMode(LASER_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(RESET_BTN, INPUT_PULLUP);

  // Turn laser ON and auto-calibrate beam brightness at boot
  digitalWrite(LASER_PIN, HIGH);
  delay(400);

  long sum = 0;
  for (int i = 0; i < 16; i++) {
    sum += analogRead(LDR_PIN);
    delay(15);
  }
  int laserHitVal = sum / 16;
  tripThreshold = laserHitVal * 0.65;  // Trigger if beam drops >35%

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  Serial.print("Laser Armed! Hit=");
  Serial.print(laserHitVal);
  Serial.print(" | Trip<");
  Serial.println(tripThreshold);
}

void loop() {
  int light = analogRead(LDR_PIN);

  // Guardrail 1: Latch alarm ON even if intruder crosses in 50ms
  if (!alarmLatched && light < tripThreshold) {
    alarmLatched = true;
    Serial.println("INTRUDER DETECTED -> ALARM LATCHED!");
  }

  // Guardrail 2: Manual Reset button clears latched alarm
  if (alarmLatched && digitalRead(RESET_BTN) == LOW) {
    alarmLatched = false;
    noTone(BUZZER_PIN);
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    Serial.println("Alarm Reset -> System Armed");
    delay(300);
  }

  if (alarmLatched) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, (millis() / 120) % 2);
    tone(BUZZER_PIN, 2400, 100);
  }

  delay(20);
}
