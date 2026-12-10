/*
  Automatic Plant Watering Bot Prototype — Arduino Uno
  TechBlueprint Lab (@techblueprint-lab)

  Parts (~$10 total):
    - Arduino Uno
    - Capacitive Soil Moisture Sensor v1.2 (Analog Out -> A0)
    - 5V Relay Module (IN -> D7, Active-Low) + 5V Mini Water Pump
    - Green LED (D4 + 220 Ohm) & Red LED (D5 + 220 Ohm)

  Engineering Guardrails:
    - Hysteresis band: Pump ON < 35% moisture, OFF > 55% (prevents rapid relay chatter)
    - Active-Low relay boot fix: write HIGH before pinMode(OUTPUT)
    - 10-second flood-safety watchdog: locks pump OFF if moisture fails to rise
*/

const int SOIL_PIN = A0;
const int RELAY_PIN = 7;
const int GREEN_LED = 4;
const int RED_LED = 5;

const int DRY_ADC = 620;  // Calibrated dry air value
const int WET_ADC = 280;  // Calibrated water cup value
const unsigned long MAX_PUMP_MS = 10000; // 10s flood-safety cutoff

bool pumpOn = false;
bool faultLock = false;
unsigned long pumpStartedAt = 0;

void setup() {
  digitalWrite(RELAY_PIN, HIGH); // Active-Low OFF BEFORE pinMode!
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  Serial.begin(9600);
  Serial.println(F("Plant Watering Bot Ready"));
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  int moisture = constrain(map(raw, DRY_ADC, WET_ADC, 0, 100), 0, 100);

  if (faultLock) {
    digitalWrite(RELAY_PIN, HIGH);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    delay(500);
    return;
  }

  // Hysteresis start (< 35% dry)
  if (!pumpOn && moisture < 35) {
    pumpOn = true;
    pumpStartedAt = millis();
    digitalWrite(RELAY_PIN, LOW); // Relay ON
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    Serial.println(F("Soil dry -> Pump ON"));
  }

  // Hysteresis stop (> 55% wet)
  if (pumpOn && moisture > 55) {
    pumpOn = false;
    digitalWrite(RELAY_PIN, HIGH); // Relay OFF
    digitalWrite(GREEN_LED, LOW);
    Serial.println(F("Soil hydrated -> Pump OFF"));
  }

  // 10-second flood-safety watchdog
  if (pumpOn && (millis() - pumpStartedAt >= MAX_PUMP_MS)) {
    pumpOn = false;
    faultLock = true;
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println(F("SAFETY CUTOFF: Check water tank or sensor!"));
  }

  delay(500);
}
