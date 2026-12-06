/*
  MOSFET High-Current Switch & PWM Motor/LED Dimmer — Arduino Uno
  TechBlueprint Lab (@techblueprint-lab)

  Wiring (IRLZ44N Logic-Level N-Channel MOSFET):
    - Arduino D9 -> 220 Ohm resistor -> MOSFET Gate (Pin 1)
    - MOSFET Gate (Pin 1) -> 10k Ohm pull-down resistor -> GND (prevents floating boot!)
    - 12V Load (+) -> 12V External Power (+)
    - 12V Load (-) -> MOSFET Drain (Pin 2)
    - MOSFET Source (Pin 3) -> Common GND (Arduino GND + 12V Power GND)
    - Flyback Diode (1N4007): Cathode (stripe) to 12V (+), Anode to MOSFET Drain (for motors/inductive loads)
*/

const int MOSFET_PIN = 9; // Hardware PWM pin (~490 Hz)

void setup() {
  pinMode(MOSFET_PIN, OUTPUT);
  digitalWrite(MOSFET_PIN, LOW); // Safe OFF state at boot
  Serial.begin(9600);
  Serial.println(F("MOSFET High-Current PWM Controller Ready"));
}

void loop() {
  // Smoothly ramp 12V motor/LED brightness 0% -> 100%
  for (int duty = 0; duty <= 255; duty += 5) {
    analogWrite(MOSFET_PIN, duty);
    delay(30);
  }
  Serial.println(F("Load at 100% (MOSFET fully saturated)"));
  delay(1000);

  // Smoothly ramp down 100% -> 0%
  for (int duty = 255; duty >= 0; duty -= 5) {
    analogWrite(MOSFET_PIN, duty);
    delay(30);
  }
  Serial.println(F("Load OFF (Gate pulled to 0V)"));
  delay(1000);
}
