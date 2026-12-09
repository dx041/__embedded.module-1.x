#include <Arduino.h>
#include "config.h"
#include "sensor.h"
#include "alarmSystem.h"

namespace {
    bool alarmState = false;
}

namespace AlarmSystem {

    static constexpr uint8_t kAlarmLeds[] = {
        Config::pAlarmLedGpio16,
        Config::pAlarmLedGpio17,
        Config::pAlarmLedGpio18,
    };

    void begin() {
        for (uint8_t pin : kAlarmLeds) {
            pinMode(pin, OUTPUT);
        }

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
        for (uint8_t pin : kAlarmLeds) {
            digitalWrite(pin, ledState);
        }
    }

    void ARDUINO_ISR_ATTR onAlarmBtnClick() {
        portENTER_CRITICAL_ISR(&btnMutex);

        const uint8_t raw = digitalRead(Config::pAlarmBtnGpio);

        if (raw == LOW) {
            turnOffAlarm();
        }

        portEXIT_CRITICAL_ISR(&btnMutex);
    }

    bool isAlarmState() {
        return alarmState;
    }
}