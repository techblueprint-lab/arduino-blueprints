/*
  Touchless Smart Trash Bin Prototype — Arduino Uno
  TechBlueprint Lab (@techblueprint-lab)

  Parts (~$8 total):
    - Arduino Uno
    - HC-SR04 Ultrasonic Sensor (Trig -> D6, Echo -> D7)
    - SG90 Micro Servo Motor (Signal -> D9)
    - Green LED (D4 + 220 Ohm) & Red LED (D5 + 220 Ohm)

  Engineering Guardrails:
    - 3-sample median filter (ignores flying dust/echo spikes)
    - Non-blocking millis() 4-second open timer
    - Hand-clearance check (waits until hand moves > 25cm before closing)
*/

#include <Servo.h>

const int TRIG_PIN = 6;
const int ECHO_PIN = 7;
const int SERVO_PIN = 9;
const int GREEN_LED = 4;
const int RED_LED = 5;

Servo lidServo;
bool lidOpen = false;
unsigned long openedAt = 0;
const unsigned long HOLD_MS = 4000;

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long dur = pulseIn(ECHO_PIN, HIGH, 25000);
  return (dur == 0) ? 999 : (dur * 0.034 / 2);
}

long medianDistanceCm() {
  long a = readDistanceCm(); delay(15);
  long b = readDistanceCm(); delay(15);
  long c = readDistanceCm();
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(0); // 0 deg = Lid Closed
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  Serial.begin(9600);
  Serial.println(F("Touchless Smart Trash Bin Ready"));
}

void loop() {
  long dist = medianDistanceCm();

  // Open lid smoothly when hand is within 20cm
  if (!lidOpen && dist < 20) {
    lidOpen = true;
    openedAt = millis();
    lidServo.write(100); // 100 deg = Lid Open
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    Serial.println(F("Hand detected -> Lid OPEN"));
  }

  // Auto-close after 4 seconds ONLY if hand is cleared (> 25cm)
  if (lidOpen && (millis() - openedAt >= HOLD_MS) && dist > 25) {
    lidOpen = false;
    lidServo.write(0);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    Serial.println(F("Clear -> Lid CLOSED"));
  }
}
