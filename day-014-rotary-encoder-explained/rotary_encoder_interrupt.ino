/*
 * KY-040 Rotary Encoder — Hardware Interrupt + Debounced Counter
 * TechBlueprint (@techblueprint-lab)
 *
 * How Quadrature Encoding Works:
 *   Inside the knob is a slotted disk with 2 contacts (CLK & DT) offset by 90°.
 *   - Clockwise (CW):         CLK changes FIRST, DT is DIFFERENT from CLK.
 *   - Counter-Clockwise (CCW): DT changes FIRST, DT MATCHES CLK.
 *
 * Two Pro Engineering Rules Included:
 *   1. Use attachInterrupt() on D2 (CLK) — polling in loop() misses clicks when
 *      you spin the knob quickly!
 *   2. Add a 5 ms interrupt debounce — mechanical contacts bounce for ~2 ms,
 *      which otherwise causes double-counting.
 */

const uint8_t CLK_PIN = 2;  // Must be hardware interrupt pin (D2 or D3 on Uno)
const uint8_t DT_PIN  = 3;
const uint8_t SW_PIN  = 4;  // Push button

volatile long encoderPos = 0;
volatile unsigned long lastIsrMs = 0;

void readEncoderISR() {
  unsigned long now = millis();
  if (now - lastIsrMs < 5) return;  // 5 ms contact bounce filter
  lastIsrMs = now;

  int clkVal = digitalRead(CLK_PIN);
  int dtVal  = digitalRead(DT_PIN);

  // If DT != CLK -> Clockwise; if DT == CLK -> Counter-Clockwise
  if (dtVal != clkVal) {
    encoderPos++;
  } else {
    encoderPos--;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  pinMode(SW_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(CLK_PIN), readEncoderISR, CHANGE);
  Serial.println("KY-040 Rotary Encoder Ready (@techblueprint-lab)");
}

void loop() {
  static long lastPrinted = 0;
  noInterrupts();
  long pos = encoderPos;
  interrupts();

  if (pos != lastPrinted) {
    lastPrinted = pos;
    Serial.print("Position: ");
    Serial.println(pos);
  }

  if (digitalRead(SW_PIN) == LOW) {
    noInterrupts();
    encoderPos = 0;
    interrupts();
    Serial.println("Button Pressed -> Counter Reset to 0");
    delay(250);
  }
}
