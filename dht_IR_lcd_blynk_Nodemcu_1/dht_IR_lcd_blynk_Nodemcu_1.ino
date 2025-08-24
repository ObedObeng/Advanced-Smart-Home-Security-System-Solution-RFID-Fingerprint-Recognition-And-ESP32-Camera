#define BLYNK_TEMPLATE_ID "TMPL39nExwbeH"
#define BLYNK_TEMPLATE_NAME "Home Security"

#include <Servo.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#define BUZZER D3
#define RED D0
#define GREEN D4
#define IR_PIN D7

int servoPos = 180;
Servo myServo;
LiquidCrystal_I2C lcd(0x3F, 16, 2);
char auth[] = "8jffOPoBikyZnftW4Y7tqLIXEnuQ_8vP";
char ssid[] = "AblyfB";
char pass[] = "Seli.2218";

DHT dht(D5, DHT22);
BlynkTimer timer;

void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);

  myServo.attach(D6);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(IR_PIN, INPUT);


  Wire.begin(D2, D1); // Initialize I2C communication
  lcd.backlight();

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

  timer.setInterval(100L, sensorReadings);

}

void sensorReadings() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
     // read the analog input pin:
  int IRState = digitalRead(IR_PIN);
  
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  Blynk.virtualWrite(V1, t);
  Blynk.virtualWrite(V0, h);

  lcd.setCursor(0, 0);
  Serial.println("Temperature:");
  lcd.print("Temp: ");
  Serial.println(t);
  lcd.print(t);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  Serial.println("Humidity:");
  lcd.print("Hum: ");
  Serial.println(h);
  lcd.print(h);
  lcd.print(" %");

    // Control the buzzer and servo based on conditions
  if (t > 30 || h > 70) {
    triggerAlarm();
  }  
  else if (IRState == 0) {
    Serial.println("Object detected!");
    Blynk.virtualWrite(V2, 1);
    openDoor();
    accessOut();
    closeDoor();
  }
  else {
    Serial.println("No object detected."); 
    Blynk.virtualWrite(V2, 0);
    resetAlarm();
    closeDoor();
  }

}

void triggerAlarm() {
    Serial.println("Emergency Exit!!!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Emergency Exit!!!");
    digitalWrite(RED, HIGH);
    // Activate buzzer
    digitalWrite(BUZZER, HIGH);
    delay(500);
    digitalWrite(BUZZER, LOW);
    delay(100);
}

void openDoor() {
      // Rotate door open
    for (int i = 180; i >= 0; i--) {
      myServo.write(i);
      delay(50);
    }
}

void closeDoor() {
      // Rotate door close
    for (int i = 0; i <= 180; i++) {
      myServo.write(i);
      delay(50);
    }
}

void resetAlarm() {
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED, LOW);
}

void accessOut() {
  digitalWrite(GREEN, HIGH); 
  Serial.println("Access OUT");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access OUT");
  digitalWrite(BUZZER, HIGH);
  delay(500);
  digitalWrite(BUZZER, LOW);
  delay(100);
}

void loop() {
  Blynk.run();
  timer.run();
}
