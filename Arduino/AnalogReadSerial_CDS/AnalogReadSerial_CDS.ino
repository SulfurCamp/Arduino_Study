const int ledPin = 9;
const int threshold = 600;  

bool ledState = false;  

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int sensorValue = analogRead(A1);

  if (sensorValue <= threshold && !ledState) {
    ledState = true;
    digitalWrite(ledPin, HIGH);

    Serial.print("sensorValue: ");
    Serial.print(sensorValue);
    Serial.print(" V : ");
    Serial.println(5 / 1024.0 * sensorValue, 4);
    Serial.println("LED ON");
  }

  else if (sensorValue > threshold && ledState) {
    ledState = false;
    digitalWrite(ledPin, LOW);
  }

  delay(10);  
}
