#include <RtcDS1302.h>
#include <LiquidCrystal_I2C.h>

#include <Arduino.h>

#include "alarm.hpp"
#include "gui.hpp"

Button confirm = Button(8);
Button left = Button(11);
Button down = Button(12);
Button right = Button(13);
unsigned int button_state;
Navig current_navig = TIME_NAV;

struct Repeat {
  bool enabled = false;
  Day day;
  Repeat(Day day) {
    this->day = day;
  }
};

Menu Gui::menu_focus = BACK;
AlarmMenu Gui::alarm_focus = BACK_ALARM;


void Gui::drawTime(RtcDateTime& now, LiquidCrystal_I2C& lcd) {
    char time[9];
    char date[11];
    snprintf(time, 9, "%02d:%02d:%02d", now.Hour(), now.Minute(), now.Second());
    snprintf(date, 11, "%02d/%02d/%d", now.Month(), now.Day(), now.Year());

    lcd.setCursor(0, 0);
    lcd.print(time);
    lcd.setCursor(0, 1);
    lcd.print(date);

    lcd.setCursor(11, 0);
    lcd.print(">Menu");

    button_state = digitalRead(confirm.pin);
    if(button_state == HIGH && !confirm.pressed) {
        current_navig = MENU_NAV;
        lcd.clear();
        confirm.pressed = true;
    }
    else if(button_state == LOW && confirm.pressed) confirm.pressed = false;
}

void Gui::drawMenu(LiquidCrystal_I2C& lcd) {
    lcd.setCursor(0, 0);
    if(menu_focus == ALARM) lcd.print(">Set Alarm");
    else lcd.print(" Set Alarm");

    lcd.setCursor(0, 1);
    if(menu_focus == ALARMS) lcd.print(">Alarms");
    else lcd.print(" Alarms");

    lcd.setCursor(10, 1);
    if(menu_focus == TIMER) lcd.print(">Timer");
    else lcd.print(" Timer");

    lcd.setCursor(11, 0);
    if(menu_focus == BACK) lcd.print(">Back");
    else lcd.print(" Back");

    button_state = digitalRead(right.pin);
    if(button_state == HIGH && !right.pressed) {
        switch(menu_focus) {
            case ALARM: menu_focus = BACK;
                        break;
            case ALARMS: menu_focus = TIMER;
                         break;
        }
        right.pressed = true;
    }
    else if(button_state == LOW && right.pressed) right.pressed = false;

    button_state = digitalRead(left.pin);
    if(button_state == HIGH && !left.pressed) {
        switch(menu_focus) {
            case BACK: menu_focus = ALARM;
                       break;
            case TIMER: menu_focus = ALARMS;
                        break;
        }
        left.pressed = true;
    }
    else if(button_state == LOW && left.pressed) left.pressed = false;

    button_state = digitalRead(down.pin);
    if(button_state == HIGH && !down.pressed) {
        switch(menu_focus) {
            case ALARM: menu_focus = ALARMS;
                        break;
            case TIMER: menu_focus = BACK;
                        break;
            case BACK: menu_focus = TIMER;
                       break;
            case ALARMS: menu_focus = ALARM;
                         break;
        }
        down.pressed = true;
    }
    else if(button_state == LOW && down.pressed) down.pressed = false;

    button_state = digitalRead(confirm.pin);
    if(button_state == HIGH && !confirm.pressed) {
        lcd.clear();
        if(menu_focus == BACK) {
        current_navig = TIME_NAV;
        }
        else if(menu_focus == ALARM) {
        current_navig = ALARM_NAV;
        }
        else {
        current_navig = TIMER_NAV;
        }

        switch(menu_focus) {
            case BACK: current_navig = TIME_NAV;
                       break;
            case ALARM: current_navig = ALARM_NAV;
                        break;
            case TIMER: current_navig = TIMER_NAV;
                        break;
            case ALARMS: current_navig = ALARMS_NAV;
                         break;
        }

        confirm.pressed = true;
    }
    else if(button_state == LOW && confirm.pressed) confirm.pressed = false;
}

void Gui::drawAlarm(LiquidCrystal_I2C& lcd) {
    static int hour = 0;
    static int minute = 0;
    static bool choosing_days = false;
    static Days repeat;
    static Repeat monday(MONDAY), tuesday(TUESDAY), wednesday(WEDNESDAY), thursday(THURSDAY), friday(FRIDAY), saturday(SATURDAY), sunday(SUNDAY);
    static Repeat* days[] = {&monday, &tuesday, &wednesday, &thursday, &friday, &saturday, &sunday};

    if(!choosing_days) {
        char time[6];
        snprintf(time, 6, "%02d:%02d", hour, minute); 
        if(alarm_focus == HOUR_ALARM) {
        lcd.setCursor(1, 1);
        // leaving blank spaces helps to clear sections without lcd.clear() which flashes the whole screen
        lcd.print("^   ");
        }

        if(alarm_focus == MINUTE_ALARM) {
        lcd.setCursor(1, 1);
        lcd.print("   ^");
        }

        lcd.setCursor(6, 0);
        if(alarm_focus == DAYS_ALARM) lcd.print(">Days");
        else lcd.print(" Days");

        lcd.setCursor(12, 1);
        if(alarm_focus == SET_ALARM) lcd.print(">Set");
        else lcd.print(" Set");

        lcd.setCursor(0, 0);
        lcd.print(time);

        lcd.setCursor(11, 0);
        if(alarm_focus == BACK_ALARM) lcd.print(">Back");
        else lcd.print(" Back");
    }

    else {
        lcd.setCursor(0, 0);
        if(alarm_focus == MONDAY_ALARM) lcd.print(">M");
        else lcd.print(" M");
        lcd.setCursor(1, 1);
        if(monday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(2, 0);
        if(alarm_focus == TUESDAY_ALARM) lcd.print(">T");
        else lcd.print(" T");
        lcd.setCursor(3, 1);
        if(tuesday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(4, 0);
        if(alarm_focus == WEDNESDAY_ALARM) lcd.print(">W");
        else lcd.print(" W");
        lcd.setCursor(5, 1);
        if(wednesday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(6, 0);
        if(alarm_focus == THURSDAY_ALARM) lcd.print(">T");
        else lcd.print(" T");
        lcd.setCursor(7, 1);
        if(thursday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(8, 0);
        if(alarm_focus == FRIDAY_ALARM) lcd.print(">F");
        else lcd.print(" F");
        lcd.setCursor(9, 1);
        if(friday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(10, 0);
        if(alarm_focus == SATURDAY_ALARM) lcd.print(">S");
        else lcd.print(" S");
        lcd.setCursor(11, 1);
        if(saturday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(12, 0);
        if(alarm_focus == SUNDAY_ALARM) lcd.print(">S");
        else lcd.print(" S");
        lcd.setCursor(14, 0);
        if(sunday.enabled) lcd.print("+");
        else lcd.print("-");

        lcd.setCursor(12, 1);
        if(alarm_focus == SET_DAYS_ALARM) lcd.print(">Set");
        else lcd.print(" Set");
        lcd.setCursor(1, 1);
    }

    button_state = digitalRead(left.pin);
    if(button_state == HIGH && !left.pressed) {
        switch(alarm_focus) {
        case BACK_ALARM: alarm_focus = DAYS_ALARM;
                            break;
        case DAYS_ALARM: alarm_focus = MINUTE_ALARM;
                            break;
        case MINUTE_ALARM: alarm_focus = HOUR_ALARM;
                            break;
        case SET_DAYS_ALARM: alarm_focus = SUNDAY_ALARM;
                                break;
        case SUNDAY_ALARM: alarm_focus = SATURDAY_ALARM;
                            break;
        case SATURDAY_ALARM: alarm_focus = FRIDAY_ALARM;
                            break;
        case FRIDAY_ALARM: alarm_focus = THURSDAY_ALARM;
                            break;
        case THURSDAY_ALARM: alarm_focus = WEDNESDAY_ALARM;
                            break;
        case WEDNESDAY_ALARM: alarm_focus = TUESDAY_ALARM;
                            break;
        case TUESDAY_ALARM: alarm_focus = MONDAY_ALARM;
                            break;                                                                                            
        }
        left.pressed = true;
    }
    else if(button_state == LOW && left.pressed) left.pressed = false;

    button_state = digitalRead(right.pin);
    if(button_state == HIGH && !right.pressed) {
        switch(alarm_focus) {
        case HOUR_ALARM: alarm_focus = MINUTE_ALARM;
                            break;
        case MINUTE_ALARM: alarm_focus = DAYS_ALARM;
                            lcd.setCursor(1, 1);
                            lcd.print("    ");
                            break;
        case DAYS_ALARM: alarm_focus = BACK_ALARM;
                            break;
        case MONDAY_ALARM: alarm_focus = TUESDAY_ALARM;
                            break;
        case TUESDAY_ALARM: alarm_focus = WEDNESDAY_ALARM;
                            break;
        case WEDNESDAY_ALARM: alarm_focus = THURSDAY_ALARM;
                            break;
        case THURSDAY_ALARM: alarm_focus = FRIDAY_ALARM;
                            break;       
        case FRIDAY_ALARM: alarm_focus = SATURDAY_ALARM;
                            break;
        case SATURDAY_ALARM: alarm_focus = SUNDAY_ALARM;
                            break;          
        case SUNDAY_ALARM: alarm_focus = SET_DAYS_ALARM;
                            break;                                                                              
        }
        right.pressed = true;
    }
    else if(button_state == LOW && right.pressed) right.pressed = false;

    button_state = digitalRead(down.pin);
    if(button_state == HIGH && !down.pressed) {
        if(alarm_focus == BACK_ALARM || alarm_focus == DAYS_ALARM) alarm_focus = SET_ALARM;
        else if(alarm_focus == SET_ALARM) alarm_focus = BACK_ALARM;
        else if(alarm_focus == HOUR_ALARM) {
        hour--;
        if(hour < 0) hour = 24 + hour;
        }
        else if(alarm_focus == MINUTE_ALARM) {
        minute--;
        if(minute < 0) minute = 60 + minute;
        }
        down.pressed = true;
    }
    else if(button_state == LOW && down.pressed) down.pressed = false;

    button_state = digitalRead(confirm.pin);
    if(button_state == HIGH && !confirm.pressed) {
        if(alarm_focus == BACK_ALARM) {
        lcd.clear();
        current_navig = MENU_NAV;
        }
        else if(alarm_focus == HOUR_ALARM && hour < 24) {
        hour++;
        if(hour == 24) hour = 0;
        }
        else if(alarm_focus == MINUTE_ALARM && minute < 60) {
        minute++;
        if(minute == 60) minute = 0;
        } 
        else if(alarm_focus == DAYS_ALARM) {
        choosing_days = true;
        lcd.clear();
        alarm_focus = MONDAY_ALARM;
        }
        else if(alarm_focus == SET_DAYS_ALARM) {
        choosing_days = false;
        lcd.clear();
        alarm_focus = SET_ALARM;
        }
        else if(alarm_focus == MONDAY_ALARM) {
        if(!monday.enabled) monday.enabled = true;
        else monday.enabled = false;
        }
        else if(alarm_focus == TUESDAY_ALARM) {
        if(!tuesday.enabled) tuesday.enabled = true;
        else tuesday.enabled = false;
        }
        else if(alarm_focus == WEDNESDAY_ALARM) {
        if(!wednesday.enabled) wednesday.enabled = true;
        else wednesday.enabled = false;
        }
        else if(alarm_focus == THURSDAY_ALARM) {
        if(!thursday.enabled) thursday.enabled = true;
        else thursday.enabled = false;
        }
        else if(alarm_focus == FRIDAY_ALARM) {
        if(!friday.enabled) friday.enabled = true;
        else friday.enabled = false;
        }
        else if(alarm_focus == SATURDAY_ALARM) {
        if(!saturday.enabled) saturday.enabled = true;
        else saturday.enabled = false;
        }
        else if(alarm_focus == SUNDAY_ALARM) {
        if(!sunday.enabled) sunday.enabled = true;
        else sunday.enabled = false;
        }
        else if(alarm_focus == SET_ALARM) {
            for(auto day : days) {
                if(day->enabled) {
                repeat.array[repeat.count] = day->day;
                repeat.count++;
                }
            }
            Alarm alarm;
            alarm.init(hour, minute, repeat);
            if(alarms.count < 10) {
                alarms.array[alarms.count] = alarm;
                alarms.count++;
            } 
            hour = 0;
            minute = 0;
            repeat.count = 0;
            current_navig = MENU_NAV;   
            lcd.clear();
        }

        confirm.pressed = true;
    }
    else if(button_state == LOW && confirm.pressed) confirm.pressed = false;
}

void Gui::drawAlarmsList(LiquidCrystal_I2C& lcd) {
    enum AlarmsList {ALARM_L, BACK_L};
    static AlarmsList alarms_focus = BACK_L;
    static unsigned int focused_alarm = 0;
    static unsigned int place = 1;

    lcd.setCursor(11, 0);
    if(alarms_focus == BACK_L) lcd.print(">Back");
    else lcd.print(" Back");

    lcd.setCursor(0, 0);
    if(alarms.count == 0) lcd.print("No Alarms");
    else {
        Alarm alarm = alarms.array[focused_alarm];
        char time[9];
        lcd.setCursor(0, 0);
        snprintf(time, 9, "%d.%02d:%02d", place, alarm.assigned_time.hour, alarm.assigned_time.minute);
        lcd.print(time);
        lcd.setCursor(0, 1);
        if(alarm.days.count == 0) {
            lcd.print("Rep: Never");
        }
        else if(alarm.days.count == 7) lcd.print("Rep: Every Day");
        else {
            lcd.print("Rep: ");

            for(unsigned int i = 0; i < alarm.days.count; i++) {
                lcd.setCursor(5 + 2 * i, 1);
                switch(alarm.days.array[i]) {
                    case MONDAY: lcd.print("M");
                                    break;
                    case TUESDAY: lcd.print("T");
                                    break;
                    case WEDNESDAY: lcd.print("W");
                                    break;
                    case THURSDAY: lcd.print("T");
                                    break;
                    case FRIDAY: lcd.print("F");
                                    break;
                    case SATURDAY: lcd.print("S");
                                    break;
                    case SUNDAY: lcd.print("S");
                                    break;
                }
            }
        }
    }

    button_state = digitalRead(right.pin);
    if(button_state == HIGH && !right.pressed) {
        if(alarms_focus == ALARM_L) alarms_focus = BACK_L;
        right.pressed = true;
    }
    else if(button_state == LOW && right.pressed) right.pressed = false;

    button_state = digitalRead(left.pin);
    if(button_state == HIGH && !left.pressed) {
        if(alarms_focus == BACK_L) alarms_focus = ALARM_L;
        left.pressed = true;
    }
    else if(button_state == LOW && left.pressed) left.pressed = false;

    button_state = digitalRead(down.pin);
    if(button_state == HIGH && !down.pressed) {
        if(alarms_focus == ALARM_L && focused_alarm < alarms.count - 1) {
            focused_alarm++;
            if(alarms.array[focused_alarm].deleted) {
                bool found = false;
                for(unsigned int i = focused_alarm + 1; i < alarms.count; i++) {
                    if(!alarms.array[focused_alarm].deleted) {
                        focused_alarm = i;
                        found = true;
                        place++;
                        lcd.clear();
                        break;
                    }
                }
                if(!found) focused_alarm--;
            }
            else {
                place++;
                lcd.clear();
            }
        }
        down.pressed = true;
    }
    else if(button_state == LOW && down.pressed) down.pressed = false;

    button_state = digitalRead(confirm.pin);
    if(button_state == HIGH && !confirm.pressed) {
        if(alarms_focus == ALARM_L && focused_alarm > 0) {
            focused_alarm--;
            place--;
            lcd.clear();
        }
        else if(alarms_focus == BACK_L) {
            focused_alarm = 0;
            place = 1;
            current_navig = MENU_NAV;
            lcd.clear();
        }
        confirm.pressed = true;
    }
    else if(button_state == LOW && confirm.pressed) confirm.pressed = false;
}

void Gui::drawTimer(LiquidCrystal_I2C& lcd, unsigned int current_day) {
    char time[9];
    snprintf(time, 9, "%02d:%02d", buzzing_alarm->assigned_time.hour, buzzing_alarm->assigned_time.minute);
    lcd.setCursor(0, 0);
    lcd.print(time);
    lcd.setCursor(0, 1);
    Day day = getDayEnum(current_day);
    switch(day) {
        case MONDAY: lcd.print("Monday");
                     break;
        case TUESDAY: lcd.print("Tuesday");
                      break;
        case WEDNESDAY: lcd.print("Wednesday");
                        break;
        case THURSDAY: lcd.print("Thursday");
                       break;
        case FRIDAY: lcd.print("Friday");
                     break;
        case SATURDAY: lcd.print("Saturday");
                       break;
        case SUNDAY: lcd.print("Sunday");
                     break;
    }
}  