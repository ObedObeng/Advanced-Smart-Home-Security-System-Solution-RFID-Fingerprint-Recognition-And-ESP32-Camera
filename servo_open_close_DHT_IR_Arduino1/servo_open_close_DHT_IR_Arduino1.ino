#include <SoftwareSerial.h>
#include <Servo.h>

Servo myServo;
int buzzerPin = 7;
int IRState = 1;
float temperature = 0;
float humidity = 0;

void setup() {
  Serial.begin(9600);
  myServo.attach(5);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    String sensorData = Serial.readStringUntil('\n');
    Serial.println(sensorData); // Print received data

    int commaIndex1 = sensorData.indexOf(',');
    int commaIndex2 = sensorData.indexOf(',', commaIndex1 + 1);

    temperature = sensorData.substring(2, commaIndex1).toFloat();
    humidity = sensorData.substring(commaIndex1 + 3, commaIndex2).toFloat();
    IRState = sensorData.substring(commaIndex2 + 4).toInt();

    // Control the buzzer and servo based on conditions
    if (temperature > 30 || humidity > 70 || IRState == 0) {
      // Activate buzzer
        digitalWrite(buzzerPin, HIGH);
        delay(500);
        digitalWrite(buzzerPin, LOW);
        delay(100);

      // Rotate door open
      for (int i = 180; i >= 0; i--) {
        myServo.write(i);
        delay(50);
      }
    } else {
      digitalWrite(buzzerPin, LOW);

      // Rotate door close
      for (int i = 0; i <= 180; i++) {
        myServo.write(i);
        delay(50);
      }
    }

    // Control the servo based on humidity
 //   myServo.write(map(humidity, 0, 100, 0, 180));
  }
}
