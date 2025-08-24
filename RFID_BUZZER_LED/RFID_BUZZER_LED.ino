#include <SPI.h>
#include <MFRC522.h>

#define MAX_TAGS 10  // Maximum number of tags
String tagIDs[MAX_TAGS] = {"F7 69 FF 49"};
String tagNames[MAX_TAGS] = {"Obed"};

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
  Serial.println("Waiting for card");
  Serial.println();
  pinMode(BUZZER, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
}

void loop() {
  digitalWrite(RED, HIGH);
  delay(1000);
  digitalWrite(RED, LOW);
  delay(1000);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);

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
  for (int i = 0; i < MAX_TAGS; i++) {
    if (tagIDs[i] == content.substring(1)) {
      personName = tagNames[i];
      tagFound = true;
      break;
    }
  }

  if (tagFound) {
    Serial.println(personName);
    Serial.println("Authorized Access");
    digitalWrite(YELLOW, HIGH);
    digitalWrite(BUZZER, HIGH);
    for (int i = 0; i < 10; i++) {
      delay(100);
      digitalWrite(BUZZER, LOW);
      delay(100);
      digitalWrite(BUZZER, HIGH);
    }
    digitalWrite(BUZZER, LOW);
    delay(2000); 

  } else {
    Serial.println("Unknown");
    Serial.println("Access denied");
    digitalWrite(RED, HIGH); //Turn on Red LED
    digitalWrite(BUZZER, HIGH);
    delay(2000);
    digitalWrite(BUZZER, LOW);
  }
}