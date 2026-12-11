/*
 * Automatic RFID Smart Door Lock Prototype (~$12 Build)
 * TechBlueprint (@techblueprint-lab)
 *
 * CRITICAL: RC522 RFID module is 3.3V ONLY! Do NOT wire VCC to 5V.
 *
 * Wiring:
 *   RC522 VCC  -> Arduino 3.3V
 *   RC522 GND  -> Arduino GND
 *   RC522 SDA  -> D10 (SS)
 *   RC522 SCK  -> D13
 *   RC522 MOSI -> D11
 *   RC522 MISO -> D12
 *   RC522 RST  -> D9
 *   SG90 Servo -> D6 (Signal), 5V, GND
 *   Green LED  -> D4 (via 220 ohm resistor)
 *   Red LED    -> D5 (via 220 ohm resistor)
 *   Buzzer     -> D3
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

constexpr uint8_t RST_PIN    = 9;
constexpr uint8_t SS_PIN     = 10;
constexpr uint8_t SERVO_PIN  = 6;
constexpr uint8_t GREEN_LED  = 4;
constexpr uint8_t RED_LED    = 5;
constexpr uint8_t BUZZER_PIN = 3;

constexpr int LOCK_ANGLE   = 0;
constexpr int UNLOCK_ANGLE = 90;
constexpr unsigned long UNLOCK_MS  = 4000;   // Auto-relock after 4s
constexpr unsigned long LOCKOUT_MS = 15000;  // 15s lockout after 3 bad scans

// Replace with your authorized RFID card UID bytes
const byte MASTER_UID[4] = {0xDE, 0xAD, 0xBE, 0xEF};

MFRC522 rfid(SS_PIN, RST_PIN);
Servo deadbolt;

uint8_t badAttempts = 0;
unsigned long lockoutUntil = 0;

bool isAuthorized(const byte *uid, byte len) {
  if (len != 4) return false;
  for (byte i = 0; i < 4; i++) {
    if (uid[i] != MASTER_UID[i]) return false;
  }
  return true;
}

void beep(int freq, int ms) {
  tone(BUZZER_PIN, freq, ms);
  delay(ms);
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  deadbolt.attach(SERVO_PIN);
  deadbolt.write(LOCK_ANGLE);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  Serial.println("RFID Door Lock Ready (3.3V RC522). Scan card...");
}

void loop() {
  // Guardrail 1: Enforce 15s security lockout after 3 bad scans
  if (millis() < lockoutUntil) {
    digitalWrite(RED_LED, (millis() / 200) % 2);
    return;
  }
  digitalWrite(RED_LED, HIGH);

  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  if (isAuthorized(rfid.uid.uidByte, rfid.uid.size)) {
    badAttempts = 0;
    Serial.println("ACCESS GRANTED -> Unlocking 4s");
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    deadbolt.write(UNLOCK_ANGLE);
    beep(1800, 140);

    delay(UNLOCK_MS);

    deadbolt.write(LOCK_ANGLE);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    beep(900, 100);
    Serial.println("AUTO-RELOCKED");
  } else {
    badAttempts++;
    Serial.print("ACCESS DENIED! Attempt ");
    Serial.println(badAttempts);
    beep(400, 300);

    if (badAttempts >= 3) {
      Serial.println("3-STRIKE LOCKOUT (15s)");
      lockoutUntil = millis() + LOCKOUT_MS;
      badAttempts = 0;
    }
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
