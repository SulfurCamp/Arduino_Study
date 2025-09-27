//#define buttonUpPin 3
//#define buttonDownPin 2
#define motorPin 13
#include <ezButton.h>

const int BUTTON_NUM = 2;
const int BUTTON_1_PIN = 2;
const int BUTTON_2_PIN = 3;

ezButton buttonArray[] = {
  ezButton(BUTTON_1_PIN),
  ezButton(BUTTON_2_PIN),
};
byte i = 0;
int motorPower = 0;

/*
int buttonUpState = 0;
int buttonDownState = 0;
int buttonUpStateOld = 0;
int buttonDownStateOld = 0;
*/

void setup() {
  //pinMode(buttonUpPin, INPUT);
  //pinMode(buttonDownPin, INPUT);
  Serial.begin(9600);
  Serial.println("Start Setup()");
  
  pinMode(motorPin, OUTPUT);
  
  for (byte i = 0; i < BUTTON_NUM; i++) {
    buttonArray[i].setDebounceTime(50); // set debounce time to 50 milliseconds
  }
  
  analogWrite(motorPin, motorPower);
}

void loop() {

  //buttonUpState = digitalRead(buttonUpPin);
  //buttonDownState = digitalRead(buttonDownPin);
  //digitalWrite(motorPin, buttonUpPin);
  for (byte i = 0; i < BUTTON_NUM; i++)
    buttonArray[i].loop(); // MUST call the loop() function first
  
   if(buttonArray[0].isPressed())
  {
    if(motorPower > 0)
    {
      motorPower-=25;
      analogWrite(motorPin, motorPower);
      Serial.println(motorPower);
    }
    else if(buttonArray[1].isPressed())
    {
      if(motorPower < 250)
      {
        motorPower+=25;
        analogWrite(motorPin, motorPower);
        Serial.println(motorPower);
      }
    }
  }








/*

  if(buttonArray[0].isPressed())
  {
    motorPower += 25;
    if(motorPower > 255)
      motorPower = 255;
    analogWrite(motorPin, motorPower);
    Serial.print("The Up button ");
    Serial.print(i + 1);
    Serial.println(" is pressed");
    Serial.print("Motor Power up: ");
    Serial.println(motorPower);
  }
   if (buttonArray[1].isPressed()) {
    motorPower -= 25;  // 10% 감소
    if (motorPower < 0) 
      motorPower = 0;  // 최소 제한
    Serial.print("The Up button ");
    Serial.print(i + 1);
    Serial.println(" is pressed");
    analogWrite(motorPin, motorPower);
    Serial.print("Motor Power Down: ");
    Serial.println(motorPower);


  for (byte i = 0; i < BUTTON_NUM; i++) {
    if (buttonArray[i].isPressed()) {
      Serial.print("The Up button ");
      Serial.print(i + 1);
      Serial.println(" is pressed");
    }

    if (buttonArray[i].isReleased()) {
      Serial.print("The button ");
      Serial.print(i + 1);
      Serial.println(" is released");
    }
  }
*/
  delay(100);
}
