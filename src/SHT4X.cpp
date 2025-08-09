#include "SHT4X.h"

SHT4X::SHT4X() {}

void SHT4X::begin() {
    Wire.begin();
    this->reset();
}

void SHT4X::reset() {
    writeCommand(SHT4X_RESET);
    delay(1000);  // Small delay after reset
}

uint32_t SHT4X::readSerialNumber() {
    writeCommand(SHT4X_SERIAL_NUMBER);
    delay(10);  // Small delay after command
    
    uint16_t serial1, serial2;

    if(!readWordPair(&serial1, &serial2)) {
        return 0; // Read failed
    }
    
    return (((uint32_t)serial1 << 16) | (uint32_t)serial2);
}

void SHT4X::setPrecision(SHT4X_Precision_t precision) {
    _precision = precision;
}

void SHT4X::setHeater(SHT4X_Heater_t heater) {
    _heater = heater;
}

SHT4X_Precision_t SHT4X::getPrecision() {
    return _precision;
}

SHT4X_Heater_t SHT4X::getHeater() {
    return _heater;
}   

void SHT4X::writeCommand(uint16_t command) {
    Wire.beginTransmission(SHT45_ADDRESS);
    Wire.write(command);
    Wire.endTransmission();
}

bool SHT4X::takeMeasurement (float *temperature, float *humidity) {
    uint8_t command;
    uint16_t duration;
    if (_heater != HEATER_OFF) {
        switch (_heater) {
            case HEATER_HIGH_1000MS:
                command = SHT4X_HIGHHEAT_1000MS;
                duration = 1100;
                break;
            case HEATER_HIGH_100MS:
                command = SHT4X_HIGHHEAT_100MS;
                duration = 110;
                break;
            case HEATER_MED_1000MS:
                command = SHT4X_MEDHEAT_1000MS;
                duration = 1100;
                break;
            case HEATER_MED_100MS:
                command = SHT4X_MEDHEAT_100MS;
                duration = 110;
                break;
            case HEATER_LOW_1000MS:
                command = SHT4X_LOWHEAT_1000MS;
                duration = 1100;
                break;
            case HEATER_LOW_100MS:
                command = SHT4X_LOWHEAT_100MS;
                duration = 110;
                break;
            default:
                break;
        }
        writeCommand(command);
        delay(duration);
    }

    switch (_precision) {
        case MEAS_HIGH:
            command = SHT4X_MEAS_HIGHPRECISION;
            duration = 9;
            break;
        case MEAS_MED:
            command = SHT4X_MEAS_MEDPRECISION;
            duration = 5;
            break;
        case MEAS_LOW:
            command = SHT4X_MEAS_LOWPRECISION;
            duration = 2;
            break;
        default:
            break;
    }
    
    writeCommand(command);
    delay(duration);

    uint16_t rawTemp, rawHumidity;

    if(!readWordPair(&rawTemp, &rawHumidity)){
        return false;
    }
    
    *temperature = -45.0 + 175.0 * ((float)rawTemp / 65535.0);
    *humidity = 100.0 * ((float)rawHumidity / 65535.0);

    return true;

}

bool SHT4X::readWordPair(uint16_t *word1, uint16_t *word2) {
    uint8_t data[6];

    Wire.requestFrom(SHT45_ADDRESS, 6);
    
    uint8_t i = 0;
    uint32_t startTime = millis();

    while (i < 6) {
        if (Wire.available()) {
            data[i++] = Wire.read();
        }
        
        if (millis() - startTime > SHT4X_TIMEOUT) {
            return false; // Timeout
        }
    }

    // Extract words
    uint16_t raw1 = (data[0] << 8) | data[1];
    uint8_t crc1  = data[2];
    uint16_t raw2 = (data[3] << 8) | data[4];
    uint8_t crc2  = data[5];

    // Validate CRCs
    if (crc8(data, 2, 0xFF) != crc1 || crc8(data + 3, 2, 0xFF) != crc2) {
        return false; // CRC check failed
    }

    *word1 = raw1;
    *word2 = raw2;
    return true;
}

uint8_t SHT4X::crc8(const uint8_t *data, uint8_t len, uint8_t crcInit)
{

  uint8_t crc = crcInit;
  uint8_t byteCtr;
  for (byteCtr = 0; byteCtr < len; ++byteCtr) {
    crc ^= data[byteCtr];
    for (uint8_t bit = 8; bit > 0; --bit) {
      if (crc & 0x80) {
        crc = (crc << 1) ^ 0x31;
      } else {
        crc = (crc << 1);
      }
    }
  }
  return crc;
}