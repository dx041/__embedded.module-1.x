#pragma once
#include <Arduino.h>

namespace AlarmSystem {
    void begin();
    void analizeSensorData(u_int16_t avgSensorData);
    void turnOffAlarm();
    bool isAlarmState();
    void alarmBlink();
    void triggerLEDs(uint8_t ledState);
    void onAlarmBtnClick();
}