/*
 * 0.96" SSD1306 OLED Display (128x64) — I2C 2-Wire Control
 * TechBlueprint (@techblueprint-lab)
 *
 * How It Works:
 *   - Self-emissive pixels: NO backlight! Black pixels are 100% OFF (infinite contrast).
 *   - Uses I2C bus (just 2 data wires: SDA = A4, SCL = A5 on Arduino Uno/Nano).
 *
 * Two Pro Engineering Rules Included:
 *   1. display.print() only draws into Arduino RAM — you MUST call display.display()
 *      to push the frame buffer onto the OLED screen!
 *   2. Wrap static text in F("...") to keep strings in Flash memory, because the
 *      128x64 pixel buffer already uses 1 KB of Arduino Uno's 2 KB SRAM!
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);

  // Standard SSD1306 I2C address is 0x3C (sometimes 0x3D)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed! Check SDA/SCL & 0x3C"));
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 8);
  display.println(F("TechBlueprint Lab"));
  display.setTextSize(2);
  display.setCursor(0, 30);
  display.println(F("OLED OK!"));

  // PRO RULE: Always call display.display() to flush RAM buffer to screen!
  display.display();
}

void loop() {
  // Update live uptime counter without blocking
  display.fillRect(0, 52, 128, 12, SSD1306_BLACK);
  display.setTextSize(1);
  display.setCursor(0, 54);
  display.print(F("Uptime: "));
  display.print(millis() / 1000);
  display.print(F("s"));
  display.display();
  delay(1000);
}
