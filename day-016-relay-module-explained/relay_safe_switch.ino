/*
 * 5V Relay Module — Safe High-Voltage Switching with Arduino
 * TechBlueprint (@techblueprint-lab)
 *
 * Why You Need a Relay Module:
 *   An Arduino GPIO pin outputs 5V at max 20-40 mA — enough for an LED,
 *   nowhere near enough for a 12V pump or 110V/230V AC lamp.
 *   A relay uses an isolated electromagnet + optocoupler so 5V safely
 *   controls high power without touching the Arduino!
 *
 * Two Pro Engineering Rules Included:
 *   1. Most 5V optocoupler relay boards are ACTIVE-LOW (LOW = ON, HIGH = OFF).
 *   2. Write HIGH BEFORE calling pinMode(RELAY_PIN, OUTPUT) in setup() —
 *      otherwise the relay briefly clicks ON during Arduino boot!
 */

const uint8_t RELAY_PIN = 7;

void setRelay(bool turnOn) {
  // Active-LOW relay module: LOW energizes the coil (ON), HIGH turns OFF
  digitalWrite(RELAY_PIN, turnOn ? LOW : HIGH);
}

void setup() {
  Serial.begin(115200);

  // PRO FIX: Set HIGH (OFF) BEFORE setting pinMode OUTPUT to prevent boot click!
  digitalWrite(RELAY_PIN, HIGH);
  pinMode(RELAY_PIN, OUTPUT);

  Serial.println("5V Relay Module Ready (@techblueprint-lab)");
}

void loop() {
  Serial.println("Relay ON (COM connected to NO)");
  setRelay(true);
  delay(2000);

  Serial.println("Relay OFF (COM connected to NC)");
  setRelay(false);
  delay(2000);
}
