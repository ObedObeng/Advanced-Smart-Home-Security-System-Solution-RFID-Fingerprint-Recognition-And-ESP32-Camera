#define BLYNK_TEMPLATE_ID "TMPL3Ei-Dsu1H"
#define BLYNK_TEMPLATE_NAME "Smart Security Home Temp"

#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);
char auth[] = "NS6ukeu-nmlLYJvkgx_19fW9sknEFM09";
char ssid[] = "Obeng";
char pass[] = "LiLpagez34@";

DHT dht(D5, DHT22);
int IR = D7;
BlynkTimer timer;

void setup() {
  Serial.begin(9600);
  Wire.begin(D2, D1); // Initialize I2C communication
  lcd.backlight();
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
  dht.begin();
  lcd.init();                       // Initialize the LCD
  lcd.backlight();                  // Turn on the backlight
  lcd.clear();                      // Clear the LCD screen
  lcd.setCursor(0, 0);
  lcd.print("Room Temperature...");
  lcd.setCursor(0, 1);
  lcd.print("& Humidity");
  delay(4000);
  lcd.clear();

  timer.setInterval(100L, DHT22sensor);

}

void DHT22sensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  Blynk.virtualWrite(V1, t);
  Blynk.virtualWrite(V0, h);

  lcd.setCursor(0, 0);
  lcd.print("Temperature: ");
  lcd.print(t);

  lcd.setCursor(0, 1);
  lcd.print("Humidity: ");
  lcd.print(h);

}

void loop() {
  Blynk.run();
  
  // read the analog input pin:
  int IRState = digitalRead(IR);

  // Check if an object is detected
  if (IRState == 0) { 
    Serial.println("Object detected!");
    Blynk.virtualWrite(V2, 1);
  } else {
    Serial.println("No object detected.");
    Blynk.virtualWrite(V2, 0);
  }

  timer.run();
}
