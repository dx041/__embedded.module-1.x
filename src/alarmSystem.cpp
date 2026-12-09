#include <Arduino.h>
#include "config.h"
#include "sensor.h"
#include "alarmSystem.h"

namespace {
    bool alarmState = false;
}

namespace AlarmSystem {

    void begin() {
        pinMode(Config::pAlarmLedGpio16, OUTPUT);
        pinMode(Config::pAlarmLedGpio17, OUTPUT);
        pinMode(Config::pAlarmLedGpio18, OUTPUT);
        pinMode(Config::pAlarmBtnGpio, INPUT_PULLUP);
        attachInterrupt(digitalPinToInterrupt(Config::pAlarmBtnGpio), onAlarmBtnClick, CHANGE);
    }

    void analizeSensorData(u_int16_t avgSensorData) {
        if (!alarmState && avgSensorData >= Config::sensorThresholdHigh) {
            alarmState = true;
        }
    }

    void turnOffAlarm() {
        if (alarmState && Sensor::getActualSensorData() >= Config::sensorThresholdHigh) {
            Serial.println("Cannot turnoff alarm during alarm-on statement");
            return;
        }
        alarmState = false;
        triggerLEDs(LOW);
    }

    void alarmBlink() {
        const uint32_t nowMs = millis();
        static bool blinkState = false;
        static uint32_t lastChangeBlinkLevel = 0;

        if ((nowMs - lastChangeBlinkLevel) < Config::alarmBlinkChangeDelayMs) {
            return;
        }

        blinkState = !blinkState;
        lastChangeBlinkLevel = millis();

        triggerLEDs(blinkState ? HIGH : LOW);
    }

    void triggerLEDs(uint8_t ledState) {
        digitalWrite(Config::pAlarmLedGpio16, ledState);
        digitalWrite(Config::pAlarmLedGpio17, ledState);
        digitalWrite(Config::pAlarmLedGpio18, ledState);
    }

    void ARDUINO_ISR_ATTR onAlarmBtnClick() {
        // portENTER_CRITICAL_ISR(&btnMutex);

        const uint8_t raw = digitalRead(Config::pAlarmBtnGpio);

        if (raw == LOW) {
            turnOffAlarm();
        }

        // portEXIT_CRITICAL_ISR(&btnMutex);
    }

    bool isAlarmState() {
        return alarmState;
    }
}