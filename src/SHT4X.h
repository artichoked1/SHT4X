#ifndef SHT4X_H
#define SHT4X_H

#include <Arduino.h>
#include <Wire.h>

#define SHT45_ADDRESS 0x44  // Default I2C address

#define SHT4X_RESET 0x94
#define SHT4X_SERIAL_NUMBER 0x89

#define SHT4X_MEAS_HIGHPRECISION 0xFD
#define SHT4X_MEAS_MEDPRECISION 0xF6
#define SHT4X_MEAS_LOWPRECISION 0xE0

#define SHT4X_HIGHHEAT_1000MS 0x39
#define SHT4X_HIGHHEAT_100MS 0x32
#define SHT4X_MEDHEAT_1000MS 0x2F
#define SHT4X_MEDHEAT_100MS 0x24
#define SHT4X_LOWHEAT_1000MS 0x1E
#define SHT4X_LOWHEAT_100MS 0x15

#define SHT4X_TIMEOUT 1000

typedef enum {
    MEAS_HIGH,
    MEAS_MED,
    MEAS_LOW
} SHT4X_Precision_t;

typedef enum {
    HEATER_OFF,
    HEATER_HIGH_1000MS,
    HEATER_HIGH_100MS,
    HEATER_MED_1000MS,
    HEATER_MED_100MS,
    HEATER_LOW_1000MS,
    HEATER_LOW_100MS
} SHT4X_Heater_t;

class SHT4X {
    public:
        SHT4X();
        void begin();
        void reset();
        uint32_t readSerialNumber();
        void setPrecision(SHT4X_Precision_t precision);
        void setHeater(SHT4X_Heater_t heater);
        SHT4X_Heater_t getHeater();
        SHT4X_Precision_t getPrecision();

        bool takeMeasurement(float *temperature, float *humidity);
    private:
        void writeCommand(uint16_t command);
        bool readData(uint8_t *data, uint8_t length);
        bool readWordPair(uint16_t *word1, uint16_t *word2);
        SHT4X_Precision_t _precision;
        SHT4X_Heater_t _heater;

        uint8_t crc8(const uint8_t *data, uint8_t len, uint8_t crcInit);
};

#endif