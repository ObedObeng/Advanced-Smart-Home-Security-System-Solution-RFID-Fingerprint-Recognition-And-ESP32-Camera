#include <SoftwareSerial.h>
#include <Adafruit_Fingerprint.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

int servoPos = 180;
Servo myServo;

SoftwareSerial mySerial(2, 3);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
LiquidCrystal_I2C lcd(0x27, 16, 2); 

uint8_t getFingerprintID();

#define MAX_TAGS 10  // Maximum number of tags
String tagIDs[MAX_TAGS] = {"99 AF 19 69", "89 6A 19 69"};
String tagNames[MAX_TAGS] = {"Obed", "Lucky"};

#define servoPin 5
#define RST_PIN 9
#define SS_PIN 10
#define BUZZER 7
#define RED 4
#define YELLOW 6
#define GREEN 8
int IRState = 1;
float temperature = 0;
float humidity = 0;

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Create MFRC522 instance

void setup() {
  Serial.begin(9600);    
  while (!Serial)
    ; // For Yun/Leo/Micro/Zero/...
  delay(100);
  Serial.println("\n\nAdafruit finger detect test");

  // set the data rate for the sensor serial port
  finger.begin(57600);
  delay(5);
  if (finger.verifyPassword())
  {
    Serial.println("Found fingerprint sensor!");
  }
  else
  {
    Serial.println("Did not find fingerprint sensor :(");
    while (1)
    {
      delay(1);
    }
  }

  finger.getTemplateCount();

  if (finger.templateCount == 0)
  {
    Serial.print("Sensor doesn't contain any fingerprint data.");
  }
  else
  {
    Serial.println("Waiting for valid finger...");
    Serial.print("Sensor contains ");
    Serial.print(finger.templateCount);
    Serial.println(" templates");
  }

  SPI.begin();           // Init SPI bus
  mfrc522.PCD_Init();    // Init MFRC522
  Serial.println("Approximate your card to the reader...");
  Serial.println();
  myServo.attach(servoPin);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  lcd.init();                       // Initialize the LCD
  lcd.backlight();                  // Turn on the backlight
  lcd.clear();                      // Clear the LCD screen
}

void loop() {
  digitalWrite(RED, HIGH); // Red led always on
  // Yellow & Green should stay off if card is not activated
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Waiting for card");

  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Show UID on serial monitor   
  Serial.print("UID tag: ");
  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  content.toUpperCase();

  bool tagFound = false;
  String personName = "";
  for (int i = 0; i < MAX_TAGS; i++) {
    if (tagIDs[i] == content.substring(1)) {
      personName = tagNames[i];
      tagFound = true;
      break;
    }
  }

  if (tagFound) {
    Serial.println();
    Serial.print("Username : ");
    Serial.println(personName);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Welcome, " + personName);
    lcd.setCursor(0, 1);
    digitalWrite(YELLOW, HIGH);
    delay(1000);
    digitalWrite(YELLOW, LOW);
    delay(1000);
    digitalWrite(BUZZER, HIGH);
    for (int i = 0; i < 10; i++) {
      delay(100);
      digitalWrite(BUZZER, LOW);
      delay(100);
      digitalWrite(BUZZER, HIGH);
    }
    digitalWrite(BUZZER, LOW);
    delay(2000);

    lcd.clear();
    lcd.print("Scan your finger ...");

    unsigned long startTime = millis(); // Start the timer
    while (millis() - startTime <= 10000) { // Scan for 10 seconds
      uint8_t fingerprintID = getFingerprintID();
      if (fingerprintID == 0) {
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Access Denied!");
        lcd.setCursor(0,1);
        lcd.print("Try Again...!");
        digitalWrite(RED, HIGH);
        digitalWrite(BUZZER, HIGH);
        for (int i = 0; i < 10; i++) {
          delay(100);
          digitalWrite(BUZZER, LOW);
          delay(100);
          digitalWrite(BUZZER, HIGH);
        }
        digitalWrite(BUZZER, LOW);
        delay(2000);
        break;
      }
      else {
        //Rotate door open
        for(int i = 180; i>=0; i--){
          myServo.write(i);
          delay(50);
        }
        digitalWrite(GREEN, HIGH); // Turn on Green LED after access granted
        Serial.println("Access Granted");
        lcd.clear();
        lcd.print("Access Granted");
        digitalWrite(BUZZER, HIGH);
        delay(500);
        digitalWrite(BUZZER, LOW);
        delay(100);

        //Rotate door close
        for(int i = 0; i<=180; i++){
          myServo.write(i);
          delay(50);
        }
      }
    }
  } else {
    Serial.println("Unknown");
    Serial.println("Access denied");    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Unknown User");
    lcd.setCursor(0, 1);
    lcd.print("Access Denied");
    // Red led blink for Unauthorize access or Unknown user
    unsigned long startTime = millis(); 
    while (millis() - startTime <= 5000) { // Run for 5 seconds
        digitalWrite(RED, HIGH);
        digitalWrite(BUZZER, HIGH);
        delay(2000);
        digitalWrite(RED, LOW);
        digitalWrite(BUZZER, LOW);
        delay(500);
    }
    lcd.clear();
  }

  sensorReading();
}

uint8_t getFingerprintID()
{
  uint8_t p = finger.getImage();
  switch (p)
  {
  case FINGERPRINT_OK:
    Serial.println("Image taken");
    break;
  case FINGERPRINT_NOFINGER:
    Serial.println("No finger detected");
    return 0;
  case FINGERPRINT_PACKETRECIEVEERR:
    Serial.println("Communication error");
    return 0;
  case FINGERPRINT_IMAGEFAIL:
    Serial.println("Imaging error");
    return 0;
  default:
    Serial.println("Unknown error");
    return 0;
  }

  // OK success!

  p = finger.image2Tz();
  switch (p)
  {
  case FINGERPRINT_OK:
    Serial.println("Image converted");
    break;
  case FINGERPRINT_IMAGEMESS:
    Serial.println("Image too messy");
    return 0;
  case FINGERPRINT_PACKETRECIEVEERR:
    Serial.println("Communication error");
    return 0;
  case FINGERPRINT_FEATUREFAIL:
    Serial.println("Could not find fingerprint features");
    return 0;
  case FINGERPRINT_INVALIDIMAGE:
    Serial.println("Could not find fingerprint features");
    return 0;
  default:
    Serial.println("Unknown error");
    return 0;
  }

  // OK converted!
  p = finger.fingerSearch();
  if (p == FINGERPRINT_OK)
  {
    Serial.println("Found a print match!");
  }
  else if (p == FINGERPRINT_PACKETRECIEVEERR)
  {
    Serial.println("Communication error");
    return 0;
  }
  else if (p == FINGERPRINT_NOTFOUND)
  {
    Serial.println("Did not find a match");
    return 0;
  }
  else
  {
    Serial.println("Unknown error");
    return 0;
  }

  // found a match!
  Serial.print("Found ID #");
  Serial.print(finger.fingerID);
  Serial.print(" with confidence of ");
  Serial.println(finger.confidence);

  return finger.fingerID;
}

void sensorReading() {
  if (Serial.available() > 0) {
    String sensorData = Serial.readStringUntil('\n');
    Serial.println(sensorData);

    int commaIndex1 = sensorData.indexOf(',');
    int commaIndex2 = sensorData.indexOf(',', commaIndex1 + 1);

    temperature = sensorData.substring(2, commaIndex1).toFloat();
    humidity = sensorData.substring(commaIndex1 + 3, commaIndex2).toFloat();
    IRState = sensorData.substring(commaIndex2 + 4).toInt();

    // Control the buzzer and servo based on conditions
    if (temperature > 30 || humidity > 70) {
      Serial.println("Emergency Exit!!!");
      digitalWrite(RED, HIGH);
      // Activate buzzer
      digitalWrite(BUZZER, HIGH);
      delay(500);
      digitalWrite(BUZZER, LOW);
      delay(100);

      // Rotate door open
      for (int i = 180; i >= 0; i--) {
        myServo.write(i);
        delay(50);
      }
    } else if (IRState == 0) {
         //Rotate door open
        for(int i = 180; i>=0; i--){
          myServo.write(i);
          delay(50);
        }
        digitalWrite(GREEN, HIGH); 
        Serial.println("Access OUT");
        digitalWrite(BUZZER, HIGH);
        delay(500);
        digitalWrite(BUZZER, LOW);
        delay(100);

        //Rotate door close
        for(int i = 0; i<=180; i++){
          myServo.write(i);
          delay(50);
        }

    } else {
      digitalWrite(BUZZER, LOW);

      // Rotate door close
      for (int i = 0; i <= 180; i++) {
        myServo.write(i);
        delay(50);
      }
    }
  }
}