#pragma once
#include <Arduino.h>
// #include "config.h"


struct SensorInstance {
    uint16_t raw = 0;
    uint16_t average = 0;
};

namespace Sensor {
    void begin();
    u_int16_t getActualSensorData();
}