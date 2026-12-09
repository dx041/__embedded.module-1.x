#include <Arduino.h>
#include "HardwareSerial.h"
#include "config.h"
#include "sensor.h"
#include "alarmSystem.h"

portMUX_TYPE btnMutex = portMUX_INITIALIZER_UNLOCKED;

void setup() {
    Serial.begin(Config::serialBeginBaud);
    
    Sensor::begin();
    AlarmSystem::begin();
}

void loop() {
    portENTER_CRITICAL(&btnMutex);

    const u_int16_t avgSensorResult = Sensor::getActualSensorData();
    AlarmSystem::analizeSensorData(avgSensorResult);

    if (AlarmSystem::isAlarmState()) {
        AlarmSystem::alarmBlink();
    }

    portEXIT_CRITICAL(&btnMutex);
}
