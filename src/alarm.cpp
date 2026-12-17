#include "alarm.hpp"

#include <Arduino.h>

Alarms alarms;
Alarm* buzzing_alarm;
bool buzzing = false;

template <typename T>
void copyArray(T* dest, T* array, size_t count) {
    for(size_t i = 0; i < count; i++) {
        dest[i] = array[i];
    }
}

Day getDayEnum(unsigned int day) {
    switch(day) {
        case 1: return MONDAY;
        case 2: return TUESDAY;
        case 3: return WEDNESDAY;
        case 4: return THURSDAY;
        case 5: return FRIDAY;
        case 6: return SATURDAY;
        case 7: return SUNDAY;
    }
}

void Time::init(unsigned int hour, unsigned int minute, unsigned int second, unsigned int day, unsigned int month, unsigned int year) {
    this->hour = hour;
    this->minute = minute;
    this->second = second;
    this->day = day;
    this->month = month;
    this->year = year;
}


void Alarm::init(unsigned int hour, unsigned int minute, Days days) {
    assigned_time.init(hour, minute, 0, 0, 0, 0);
    this->days.count = days.count;
    copyArray(this->days.array, days.array, days.count);
}

bool Alarm::checkAlarm(unsigned int current_hour, unsigned int current_minute, unsigned int current_second, unsigned int current_day) {
    if(assigned_time.hour == current_hour && assigned_time.minute == current_minute && assigned_time.second == current_second) {
        if(days.count == 0) return true;
        else {
            if(inArray(getDayEnum(current_day), days.array)) return false;
        }
    }
}