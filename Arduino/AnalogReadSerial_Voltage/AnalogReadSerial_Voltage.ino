void setup() {
  Serial.begin(9600);
}
void loop() {
 
  int sensorValue = analogRead(A0);
 
  Serial.print(sensorValue);
  Serial.print("V : ");
  Serial.println(5/1024.0 * sensorValue, 4);
  delay(1); 
}
