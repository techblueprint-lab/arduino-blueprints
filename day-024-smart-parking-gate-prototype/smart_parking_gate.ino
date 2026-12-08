/*
  Automated Smart Parking Gate & Space Counter — Arduino Uno Prototype
  TechBlueprint Lab (@techblueprint-lab)

  Parts (~$9 total):
    - Arduino Uno
    - HC-SR04 Ultrasonic Sensor (Trig -> D6, Echo -> D7)
    - SG90 Micro Servo Motor (Signal -> D9, 5V external/USB)
    - Green LED (D4 + 220 Ohm) & Red LED (D5 + 220 Ohm)

  Features:
    - 3-sample median ultrasonic filter (rejects false distance spikes)
    - Non-blocking millis() 3-second gate hold timer
    - Tracks remaining parking spots (MAX_SPOTS = 5)
*/

#include <Servo.h>

const int TRIG_PIN = 6;
const int ECHO_PIN = 7;
const int SERVO_PIN = 9;
const int GREEN_LED = 4;
const int RED_LED = 5;

const int MAX_SPOTS = 5;
int freeSpots = MAX_SPOTS;

Servo gateServo;
bool gateOpen = false;
unsigned long gateOpenedAt = 0;
const unsigned long HOLD_MS = 3000;

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long dur = pulseIn(ECHO_PIN, HIGH, 25000); // 25ms timeout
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

  gateServo.attach(SERVO_PIN);
  gateServo.write(0); // 0 deg = Gate Closed
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  Serial.begin(9600);
  Serial.println(F("Smart Parking Gate Ready | Free Spots: 5"));
}

void loop() {
  long dist = medianDistanceCm();

  if (!gateOpen && dist < 15 && freeSpots > 0) {
    gateOpen = true;
    gateOpenedAt = millis();
    freeSpots--;
    gateServo.write(90); // 90 deg = Gate Open
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    Serial.print(F("Car Entered! Free Spots: "));
    Serial.println(freeSpots);
  }

  // Non-blocking auto-close after 3s once car clears sensor
  if (gateOpen && (millis() - gateOpenedAt >= HOLD_MS) && dist > 20) {
    gateOpen = false;
    gateServo.write(0);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    Serial.println(F("Gate Closed"));
  }
}
