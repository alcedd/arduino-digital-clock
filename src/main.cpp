#include <Arduino.h>

#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <LiquidCrystal_I2C.h>

#include "alarm.hpp"
#include "gui.hpp"

LiquidCrystal_I2C lcd(0x27, 16, 2);
ThreeWire wire(4, 3, 2);
RtcDS1302<ThreeWire> Rtc(wire);

const int buzzer = 9;

RtcDateTime now;

// void printAlarms() {
//   for(size_t i = 0; i < alarms.count; i++) {
//     Serial.print(alarms.array[i].assigned_time.hour);
//     Serial.print(' ');
//     Serial.println(alarms.array[i].assigned_time.minute);
//   }
// }

void alarmButton() {
  button_state = digitalRead(confirm.pin);
  if(button_state == HIGH) {
    buzzing = false;
  }
}

void ringAlarm() {
  tone(buzzer, 1000);
  delay(500);
  noTone(buzzer);
  delay(500);
}

void setup() {
  Serial.begin(9600);
  Rtc.Begin();
  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  //RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);
  //Rtc.SetDateTime(compiled + 7);
}

void loop() {
  now = Rtc.GetDateTime();
  switch(current_navig) {
    case MENU_NAV: Gui::drawMenu(lcd);
               break;
    case TIME_NAV: Gui::drawTime(now, lcd);
               break;
    case ALARM_NAV: Gui::drawAlarm(lcd);
                    break;
    case TIMER_NAV: Gui::drawTimer(lcd);
                    break;
    case ALARMS_NAV: Gui::drawAlarmsList(lcd);
                     break;
  }

  alarmButton();

  //printAlarms();

  if(!buzzing) {
    for(size_t i = 0; i < alarms.count; i++) {
      if(!alarms.array[i].deleted) {
        if(alarms.array[i].checkAlarm(now.Hour(), now.Minute(), now.Second(), now.Day())) {
          buzzing = true;
          buzzing_alarm = &alarms.array[i];
          break;
        }
      }
    }
  }
  else {
    ringAlarm();
  };
}
 