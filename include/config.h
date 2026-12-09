#pragma once
#include <Arduino.h>

extern portMUX_TYPE btnMutex;

namespace Config {
    constexpr unsigned long serialBeginBaud = 115200;

    constexpr uint8_t pLDRGpio = 7;
    constexpr uint8_t pAlarmBtnGpio = 4;
    constexpr uint8_t pAlarmLedGpio16 = 16;
    constexpr uint8_t pAlarmLedGpio17 = 17;
    constexpr uint8_t pAlarmLedGpio18 = 18;

    constexpr uint8_t sensorSamplesBufferSize = 10;
    constexpr uint8_t sensorAnalogResolutionBits = 12;
    constexpr uint16_t sensorThresholdHigh = 3300;
    constexpr uint16_t sensorThresholdLow = 2400;

    constexpr uint16_t alarmBlinkChangeDelayMs = 100;
}
