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

/*
int motorPower = 0;
int buttonUpState = 0;
int buttonDownState = 0;
int buttonUpStateOld = 0;
int buttonDownStateOld = 0;
*/

void setup() {
  //pinMode(buttonUpPin, INPUT);
  //pinMode(buttonDownPin, INPUT);

  
  for (byte i = 0; i < BUTTON_NUM; i++) {
    buttonArray[i].setDebounceTime(50); // set debounce time to 50 milliseconds
  }
  
  pinMode(motorPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Start Setup()"); 
  //analogWrite(motorPin, motorPower);
}

void loop() {

  //buttonUpState = digitalRead(buttonUpPin);
  //buttonDownState = digitalRead(buttonDownPin);
  //digitalWrite(motorPin, buttonUpPin);
  for (byte i = 0; i < BUTTON_NUM; i++)
    buttonArray[i].loop(); // MUST call the loop() function first
  
  for (byte i = 0; i < BUTTON_NUM; i++) {
    if (buttonArray[i].isPressed()) {
      Serial.print("The button ");
      Serial.print(i + 1);
      Serial.println(" is pressed");
    }

    if (buttonArray[i].isReleased()) {
      Serial.print("The button ");
      Serial.print(i + 1);
      Serial.println(" is released");
    }
  }

  delay(100);

}
