int ledPin = 9;         // the PWM pin the LED is attached to
int brightness = 0;  // how bright the LED is
int fadeAmount = 5;  // how many points to fade the LED by
int potPin = A0;
int potValue = 0;
int voltage = 0;

// the setup routine runs once when you press reset:
void setup() {
  // declare pin 9 to be an output:
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

// the loop routine runs over and over again forever:
void loop() {

  int potValue = analogRead(potPin);  // 0~1023 값
  float voltage = potValue * (5.0 / 1023.0);  // 0~5V 변환
  float brightness = potValue * (255.0 / 1023.0);  // 0~255로 부드럽게 변환

  analogWrite(ledPin, (int)brightness);  // PWM은 int로 넣어야 함

  Serial.print("Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");
  Serial.print("brightness: ");
  Serial.println(brightness, 2);

  delay(500);
 
}
