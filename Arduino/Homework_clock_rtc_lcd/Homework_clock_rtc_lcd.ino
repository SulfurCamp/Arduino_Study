#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DS1302.h>
#include <MsTimer2.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
DS1302 rtc(4, 5, 6);

Time t;

void setup() {
  rtc.halt(false);
  rtc.writeProtect(false);

  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  MsTimer2::set(1000, SecondTime); // 1초(1000ms)마다 displayTime 발생
  MsTimer2::start();
}
void SecondTime()
{
  t = rtc.getTime();

  char line1[17];
  char line2[17];
  char day[4];

  sprintf(line1, "%04d %02d %02d", t.year, t.mon, t.date);

  strncpy(day, rtc.getDOWStr(), 3);
  day[3] = '\0';
  
  sprintf(line2, "%02d:%02d:%02d %s", t.hour, t min, t.sec, day);

  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.print(" ");  
  lcd.setCursor(0, 1);
  lcd.print(line2);
  lcd.print(" "); 
}
void loop() {
}
