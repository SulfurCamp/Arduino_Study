#define motorPin 9
#define BUTTON_OFF 0
#define BUTTON1_ON 1
#define BUTTON2_ON 2

const int BUTTON_NUM = 2;
const int BUTTON_1_PIN = 2;
const int BUTTON_2_PIN = 3;
int motorPower = 0;
volatile int buttonState;

volatile unsigned long lastDebounceTime1 = 0;
volatile unsigned long lastDebounceTime2 = 0;
const unsigned long debounceDelay = 200;  // 200ms 디바운스 시간

void setup() {
  pinMode(BUTTON_1_PIN, INPUT_PULLUP);
  pinMode(BUTTON_2_PIN, INPUT_PULLUP);
  pinMode(motorPin, OUTPUT);
 
  attachInterrupt(digitalPinToInterrupt(BUTTON_1_PIN), button1Isr, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_2_PIN), button2Isr, FALLING);

  Serial.begin(9600);
  Serial.println("Start Setup()");
}

void loop() {
  if(buttonState != BUTTON_OFF)
  {
    int currentButton = buttonState;
    buttonState = BUTTON_OFF;

    if(currentButton == BUTTON1_ON)
    {
      if(motorPower > 0)
      {
        motorPower-=25;
      }
    }
    else if(currentButton == BUTTON2_ON)
    {
      if(motorPower < 250)
      {
          motorPower+=25;
      }
    }
    analogWrite(motorPin, motorPower);
    Serial.println(motorPower);

    attachInterrupt(digitalPinToInterrupt(BUTTON_1_PIN), button1Isr, FALLING);
    attachInterrupt(digitalPinToInterrupt(BUTTON_2_PIN), button2Isr, FALLING);
  }
}
void button1Isr()
{
  unsigned long currentTime = millis();
  if(currentTime - lastDebounceTime1 > debounceDelay)
  {
    buttonState = BUTTON1_ON;
    lastDebounceTime1 = currentTime;
    detachInterrupt(digitalPinToInterrupt(BUTTON_1_PIN));
  }
}
void button2Isr()
{
  unsigned long currentTime = millis();
  if (currentTime - lastDebounceTime2 > debounceDelay) {
    buttonState = BUTTON2_ON;
    lastDebounceTime2 = currentTime;
    detachInterrupt(digitalPinToInterrupt(BUTTON_2_PIN));
  }
}
