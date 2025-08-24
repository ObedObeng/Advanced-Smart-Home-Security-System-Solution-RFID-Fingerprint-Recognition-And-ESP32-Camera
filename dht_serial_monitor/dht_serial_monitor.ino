#define BLYNK_TEMPLATE_ID "TMPL3Ei-Dsu1H"
#define BLYNK_TEMPLATE_NAME "Smart Security Home Temp"

#include <LiquidCrystal_I2C.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

#define DHTPIN D5          // DHT sensor data pin
#define DHTTYPE DHT22      // DHT 22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  Serial.print("Humidity: ");
  Serial.print(h);
  Serial.print("%\t"); // Add a tab for spacing
  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.println("°C"); // Add a newline for readability

  delay(2000);
}
