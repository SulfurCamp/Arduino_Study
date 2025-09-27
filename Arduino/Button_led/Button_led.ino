

// constants won't change. They're used here to set pin numbers:
//const int buttonPin = 2;  // the number of the pushbutton pin
//const int ledPin = 13;    // the number of the LED pin
#define buttonPin 3
#define ledPin 13

// variables will change:
int buttonState = 0;  // variable for reading the pushbutton status
int buttonStateOld = 0; 
int buttonFlag = 0;
int cnt=0;
void setup() {
  Serial.begin(9600);
  // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(buttonPin, INPUT);
}

void loop() {
  // read the state of the pushbutton value:
  buttonState = digitalRead(buttonPin);
  if(buttonState != buttonStateOld)
  {
    if(buttonState)
    {
      buttonFlag = !buttonFlag;
      Serial.print("buttonFlag : ");
      Serial.println(buttonFlag);
      // check if the pushbutton is pressed. If it is, the buttonState is HIGH:
      if (buttonFlag == HIGH) {
        // turn LED on:
        digitalWrite(ledPin, HIGH);
      } else {
        // turn LED off:
        digitalWrite(ledPin, LOW);
      }
      Serial.print("cnt : ");
      Serial.println(cnt++);
    }
    buttonStateOld = buttonState;
  }
}
