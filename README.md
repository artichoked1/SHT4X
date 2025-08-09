# Arduino Library for SHT4X sensor series

This library is for Sensirion's SHT4X series of temp/humidity sensors. It is based on the SHT45 datasheet and has been tested with the SHT45. It is designed to be slightly more lightweight than Adafruit's library and with no dependencies like BusIO.

## Installation

Just download the repo as a zip and go to `Sketch / Include Library / Add .ZIP Library...` in the Arduino IDE. 

You can also clone the repo into your `libraries` folder.

Or add it to your `platformio.ini` file under `lib_deps`:

```ini
lib_deps =
    https://github.com/artichoked1/SHT4X.git#1.0.0
```

## Usage
```cpp
#include "SHT4X.h"

// Initialise the sensor
SHT4X sht4x;
sht4x.setPrecision(MEAS_HIGH);
sht4x.setHeater(HEATER_OFF);
sht4x.begin();

// Read temp and humidity.
float temperature, humidity;
sht4x.takeMeasurement(&temperature, &humidity);
```