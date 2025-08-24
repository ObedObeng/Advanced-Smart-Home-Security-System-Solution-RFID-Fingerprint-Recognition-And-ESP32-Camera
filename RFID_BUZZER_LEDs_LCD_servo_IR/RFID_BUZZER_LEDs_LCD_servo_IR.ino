#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
int servoPin=5;
int servoPos = 180;
Servo myServo;
// analog pin A0 has an Infrared sensor attached to it.
int IR = A0;

LiquidCrystal_I2C lcd(0x27, 16, 2); 

#define MAX_TAGS 10  // Maximum number of tags
String tagIDs[MAX_TAGS] = {"F7 69 FF 49", "99 AF 19 69"};
String tagNames[MAX_TAGS] = {"Lucky", "Obed"};

#define RST_PIN 9
#define SS_PIN 10
#define BUZZER 7
#define RED 4
#define YELLOW 6
#define GREEN 8

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Create MFRC522 instance

void setup() {
  Serial.begin(9600);    // Initialize serial communications with the PC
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
  int IRState = analogRead(IR);
  digitalWrite(RED, HIGH); // Red led always on
  // Yellow & Green should stay off if card is not activated
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);

    // Check if an Object is inside the system
  if (IRState < 100) { 
    Serial.println("Object detected!");
    //Rotate door open
    for(int i = 180; i>=0; i--){
    myServo.write(i);
    delay(50);
    }     
  } else {
    Serial.println("No object detected.");
    //Rotate  door close
    for(int i = 0; i<=180; i++){
    myServo.write(i);
    delay(50);
    }    
  }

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
  Serial.println();
  Serial.print("Username : ");  
  content.toUpperCase();

  bool tagFound = false;
  String personName = "";
  Serial.println(personName);
  Serial.println("Authorized Access");
  for (int i = 0; i < MAX_TAGS; i++) {
    if (tagIDs[i] == content.substring(1)) {
      personName = tagNames[i];
      tagFound = true;
      break;
    }
  }

  if (tagFound) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Welcome, " + personName);
    lcd.setCursor(0, 1);
    digitalWrite(YELLOW, HIGH);
    digitalWrite(BUZZER, HIGH);
    for (int i = 0; i < 10; i++) {
      delay(100);
      digitalWrite(BUZZER, LOW);
      delay(100);
      digitalWrite(BUZZER, HIGH);
      // lcd.clear();
      // lcd.setCursor(0, 0);
      // lcd.print("Scan your finger ...");
    }
    digitalWrite(BUZZER, LOW);
    delay(2000);

    Serial.println("Scan your finger ...");
    //Rotate door open
    for(int i = 180; i>=0; i--){
    myServo.write(i);
    delay(50);
    } 

    digitalWrite(GREEN, HIGH); //Turn on Green LED after access granted
    Serial.println("Access Granted");
    lcd.clear();
    lcd.print("Access Granted");
    digitalWrite(BUZZER, HIGH);
    delay(500);
    digitalWrite(BUZZER, LOW);
    delay(100);

    //Rotate  door close
    for(int i = 0; i<=180; i++){
    myServo.write(i);
    delay(50);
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
}
