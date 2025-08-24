/*
 Infrared Sensor Digital Read Example by miliohm.com
*/

// analog pin A0 has an Infrared sensor attached to it.
int IR = D7;

// the setup routine runs once when you press reset:
void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(9600);
}

// the loop routine runs over and over again forever:
void loop() {
  // read the analog input pin:
  int IRState = digitalRead(IR);

  // Check if an object is detected
  if (IRState == 0) { // Adjust the threshold value as needed
    Serial.println("Object detected!");
  } else {
    Serial.println("No object detected.");
  }

  delay(500);        // delay in between reads for stability
}