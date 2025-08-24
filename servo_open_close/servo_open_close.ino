#include <Servo.h>
int servoPin=5;
int servoPos = 180;
Servo myServo;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  myServo.attach(servoPin);
}

void loop() {
    //Rotate door open
    for(int i = 180; i>=0; i--){
    myServo.write(i);
    delay(50);
    } 

        //Rotate  door close
    for(int i = 0; i<=180; i++){
    myServo.write(i);
    delay(50);
    }

}
