/*
 * 28BYJ-48 Stepper Motor — Smooth 8-Step Half-Step Control via ULN2003
 * TechBlueprint (@techblueprint-lab)
 *
 * Physics & Specs:
 *   - 4 stator coils (A, B, C, D) energized in an 8-step Half-Step sequence
 *   - With the internal 1:64 reduction gearbox:
 *       4,096 half-steps = 1 full 360° revolution (0.088° per step!)
 *
 * Two Pro Engineering Rules Included:
 *   1. NEVER drive stepper coils directly from Arduino GPIO pins — coils pull
 *      200-400 mA and produce inductive flyback spikes. Always use a ULN2003
 *      (or A4988) driver + external 5V supply with common GND!
 *   2. Call releaseCoils() when idle — otherwise coils stay energized, wasting
 *      battery and heating up the motor housing.
 */

const uint8_t COIL_PINS[4] = {8, 9, 10, 11};  // IN1, IN2, IN3, IN4 on ULN2003
const int STEPS_PER_REV = 4096;               // 8-step half-step mode

// 8-step Half-Step sequence for smooth torque & 0.088° precision
const uint8_t HALF_STEP_SEQ[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1}
};

void stepMotor(int steps, int stepDelayUs = 1100) {
  int dir = (steps >= 0) ? 1 : -1;
  int total = abs(steps);
  static int seqIdx = 0;

  for (int i = 0; i < total; i++) {
    seqIdx = (seqIdx + dir + 8) % 8;
    for (int c = 0; c < 4; c++) {
      digitalWrite(COIL_PINS[c], HALF_STEP_SEQ[seqIdx][c]);
    }
    delayMicroseconds(stepDelayUs);
  }
}

void releaseCoils() {
  // Power down coils when idle to prevent overheating & battery drain
  for (int c = 0; c < 4; c++) {
    digitalWrite(COIL_PINS[c], LOW);
  }
}

void setup() {
  Serial.begin(115200);
  for (int c = 0; c < 4; c++) {
    pinMode(COIL_PINS[c], OUTPUT);
  }
  releaseCoils();
  Serial.println("28BYJ-48 Stepper Ready (@techblueprint-lab)");
}

void loop() {
  Serial.println("Rotating +360 deg (4,096 half-steps)...");
  stepMotor(STEPS_PER_REV);
  releaseCoils();
  delay(800);

  Serial.println("Rotating -180 deg (2,048 half-steps)...");
  stepMotor(-(STEPS_PER_REV / 2));
  releaseCoils();
  delay(1200);
}
