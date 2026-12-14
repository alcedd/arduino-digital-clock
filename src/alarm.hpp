#pragma once 

#include <Arduino.h>

enum Day {MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY, SATURDAY, SUNDAY};

template<typename T>
bool inArray(T object, T* objects) {
    for(size_t i = 0; i < sizeof(objects) / sizeof(objects[0]); i++) {
        if(object == objects[i]) return true;
    }
    return false;
}

Day getDayEnum(unsigned int day);

struct Time {
  unsigned int hour, minute, second, day, month, year;
  void init(unsigned int hour, unsigned int minute, unsigned int second, unsigned int day, unsigned int month, unsigned int year);
};

struct Days {
    Day array[7];
    unsigned int count = 0;
};

struct Alarm {
    Time assigned_time;
    bool is_repeat;
    bool deleted = false;
    bool repeat_every_day = false;
    Day repeat[7];
    unsigned int day_count;
    
    void init(unsigned int hour, unsigned int minute, Days days);
    bool checkAlarm(unsigned int current_hour, unsigned int current_minute, unsigned int current_second, unsigned int current_day);
};

struct Alarms {
    Alarm array[10];
    unsigned int count;
};

extern Alarms alarms;