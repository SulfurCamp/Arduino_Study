// constants won't change. They're used here to set pin numbers:
//const int buttonPin = 2;  // the number of the pushbutton pin
//const int ledPin = 13;    // the number of the LED pin
#define buttonPin 2
#define ledPin 13

// variables will change:
int buttonState = 0;  // variable for reading the pushbutton status
int buttonStateOld = 0; 
int buttonFlag = 0;
int cnt=0;
int i;
unsigned long arrayMicros[10];
void setup() {
  Serial.begin(9600);
  // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(buttonPin, INPUT);
}

void loop() {
  // read the state of the pushbutton value:
  arrayMicros[i++] = micros();
  buttonState = digitalRead(buttonPin);
  if(buttonState != buttonStateOld)   //버턴의 상태가 변경시
  {
    int j = 0;
    do {       
      Serial.print(j);
      Serial.print(" : ");
      Serial.println(arrayMicros[j++]);
    }while(j<10);

    if(buttonState)   //버턴이 On일때
    {
      buttonFlag = !buttonFlag;   //Toggle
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
  if(i>=10)
  {
    i = 0;
    memset(arrayMicros,0,sizeof(arrayMicros));
  }
}
