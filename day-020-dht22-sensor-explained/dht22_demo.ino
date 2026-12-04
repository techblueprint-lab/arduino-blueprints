/*
  DHT22 Temperature & Humidity Sensor — Arduino Uno Demo
  TechBlueprint Lab (@techblueprint-lab)

  Wiring:
    DHT22 Pin 1 (VCC)  -> Arduino 5V
    DHT22 Pin 2 (DATA) -> Arduino D2 (with 10k Ohm pull-up resistor to 5V)
    DHT22 Pin 3 (NC)   -> Not Connected
    DHT22 Pin 4 (GND)  -> Arduino GND
*/

#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  Serial.println(F("DHT22 Sensor Ready (2s polling interval)"));
}

void loop() {
  // CRITICAL: DHT22 max sampling rate is 0.5 Hz (1 reading every 2 seconds)
  delay(2000);

  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();

  // Always check isnan() in case a 1-wire timing packet drops
  if (isnan(humidity) || isnan(tempC)) {
    Serial.println(F("Read failed — check 10k pull-up resistor!"));
    return;
  }

  float heatIndexC = dht.computeHeatIndex(tempC, humidity, false);

  Serial.print(F("Humidity: "));
  Serial.print(humidity, 1);
  Serial.print(F("%  |  Temp: "));
  Serial.print(tempC, 1);
  Serial.print(F(" C  |  Feels Like: "));
  Serial.print(heatIndexC, 1);
  Serial.println(F(" C"));
}
