#pragma once 

#include <LiquidCrystal_I2C.h>
#include <RtcDS1302.h>

enum Menu {ALARM, TIMER, ALARMS, BACK};
enum AlarmMenu {HOUR_ALARM, MINUTE_ALARM, DAYS_ALARM, MONDAY_ALARM, TUESDAY_ALARM, WEDNESDAY_ALARM, THURSDAY_ALARM, FRIDAY_ALARM, SATURDAY_ALARM, SUNDAY_ALARM, SET_ALARM, BACK_ALARM, SET_DAYS_ALARM};
enum BuzzingMenu {BACK_B, DELAY_B};
enum Navig {MENU_NAV, TIME_NAV, ALARM_NAV, TIMER_NAV, ALARMS_NAV, BUZZING_NAV};

extern Navig current_navig;

struct Button {
  int pin;
  bool pressed;
  Button(int pin, bool pressed=false) {
    this->pin = pin;
    this->pressed = pressed;
    pinMode(pin, INPUT);
  }
};

extern Button confirm;
extern Button left;
extern Button down;
extern Button right;
extern unsigned int button_state;

namespace Gui {
    //keep track of a selected(focused) item in the interface
    extern Menu menu_focus;
    extern AlarmMenu alarm_focus;

    void drawTime(RtcDateTime& now, LiquidCrystal_I2C& lcd);
    void drawMenu(LiquidCrystal_I2C& lcd);
    void drawAlarm(LiquidCrystal_I2C& lcd);
    void drawAlarmsList(LiquidCrystal_I2C& lcd);
    void drawTimer(LiquidCrystal_I2C& lcd);
    void drawBuzzing(LiquidCrystal_I2C& lcd);
}