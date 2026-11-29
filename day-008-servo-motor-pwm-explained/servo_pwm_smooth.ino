/*
 * SG90 Servo Motor — Smooth Non-Blocking PWM Control
 * TechBlueprint (@techblueprint-lab)
 *
 * How PWM Angle Control Works (50 Hz / 20 ms Period):
 *   1.0 ms HIGH pulse ->   0° (full left)
 *   1.5 ms HIGH pulse ->  90° (center)
 *   2.0 ms HIGH pulse -> 180° (full right)
 *
 * Two Pro Engineering Guardrails Included:
 *   1. Non-blocking millis() easing — never freezes your Arduino loop with delay(),
 *      so buttons, sensors, or serial commands stay responsive mid-sweep.
 *   2. Power rule: For servos under load (or multiple servos), power the red wire
 *      from an external 5V (1A+) supply and share GND with Arduino — drawing
 *      servo stall current from Arduino's 5V USB pin causes brownout resets!
 */

#include <Servo.h>

const uint8_t SERVO_PIN = 9;
const unsigned long STEP_INTERVAL_MS = 18;  // Smooth 1-degree step every 18 ms

Servo myServo;

int currentAngle = 0;
int targetAngle  = 180;
unsigned long lastStepMs = 0;

void setup() {
  Serial.begin(115200);
  // attach(pin, minPulseUs, maxPulseUs) calibrates 0°..180° cleanly for SG90
  myServo.attach(SERVO_PIN, 1000, 2000);
  myServo.write(currentAngle);

  Serial.println("SG90 Smooth Servo Ready (@techblueprint-lab)");
  Serial.println("Send an angle (0-180) in Serial Monitor, or watch auto-sweep.");
}

void loop() {
  // Optional: let user type any target angle (0-180) in Serial Monitor
  if (Serial.available() > 0) {
    int incoming = Serial.parseInt();
    if (incoming >= 0 && incoming <= 180) {
      targetAngle = incoming;
      Serial.print("New target angle: ");
      Serial.println(targetAngle);
    }
    while (Serial.available() > 0) Serial.read();
  }

  // Non-blocking smooth step using millis() — zero delay() freeze!
  unsigned long now = millis();
  if (now - lastStepMs >= STEP_INTERVAL_MS) {
    lastStepMs = now;

    if (currentAngle < targetAngle) {
      currentAngle++;
      myServo.write(currentAngle);
    } else if (currentAngle > targetAngle) {
      currentAngle--;
      myServo.write(currentAngle);
    } else {
      // Auto-toggle between 0° and 180° when idle
      targetAngle = (currentAngle == 0) ? 180 : 0;
    }
  }
}
