// constants won't change. They're used here to set pin numbers:
//volatile
//const int buttonPin = 2;
//const int ledPin = 13;
#define buttonPin 2
#define ledPin 13
// variables will change:

int buttonState = 0;  // variable for reading the pushbutton status
int lastbuttonState = 0;
int pressCount = 0;
int ledState = 0;

void setup() {
  Serial.begin(9600);
  // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(buttonPin, INPUT);
}

void loop() {
  // read the state of the pushbutton value:
  int buttonState = digitalRead(buttonPin);
  
  // check if the pushbutton is pressed. If it is, the buttonState is HIGH:
   if (buttonState != lastbuttonState && buttonState == HIGH) {
    
    ledState = !ledState;
    digitalWrite(ledPin, ledState);

    Serial.print("buttonState: ");
    Serial.println(ledState);
    Serial.println("...............");
    pressCount++;
    Serial.print("ButtonCount: ");
    Serial.println(pressCount);
    Serial.println("...............");
    }

    // 상태 업데이트
    lastbuttonState = buttonState;
  
}
