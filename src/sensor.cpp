#include <Arduino.h>
#include "config.h"
#include "esp32-hal-adc.h"
#include "sensor.h"

namespace {
    u_int16_t sensorBuffer[Config::sensorSamplesBufferSize];
    u_int16_t sum = 0;
    size_t writeToIndex = 0;
    size_t count = 0;
}

namespace Sensor {
    void begin() {
        analogReadResolution(Config::sensorAnalogResolutionBits);
        analogSetPinAttenuation(Config::pLDRGpio, ADC_11db);
    }

    u_int16_t getActualSensorData() {
        SensorInstance sensor;
        sensor.raw = analogRead(Config::pLDRGpio);

        if (count == Config::sensorSamplesBufferSize) {
            sum -= sensorBuffer[writeToIndex];
        } else {
            count++;
        }

        sensorBuffer[writeToIndex] = sensor.raw;
        sum += sensor.raw;
        writeToIndex = (writeToIndex + 1) % Config::sensorSamplesBufferSize;
        
        sensor.average = static_cast<uint16_t>(sum / count);
        return sensor.average;
    }
}