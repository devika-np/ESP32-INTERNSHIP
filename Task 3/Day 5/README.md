# Day 5 – DHT22 Temperature and Humidity Sensor Integration

## Objective
To interface the DHT22 sensor with ESP32 and measure temperature and relative humidity using a single-wire communication protocol.

## Components Used
- ESP32 development board
- DHT22 temperature and humidity sensor
- 10 kΩ pull-up resistor
- Jumper wires
- Breadboard

## Hardware Connections

| DHT22 Pin | ESP32 Connection |
|---|---|
| VCC | 3.3 V |
| DATA | GPIO 4 |
| GND | GND |

A 10 kΩ pull-up resistor is connected between DATA and 3.3 V.

## Implementation
- Interfaced DHT22 with ESP32.
- Read temperature in Celsius.
- Read relative humidity in percentage.
- Implemented error handling for invalid readings.
- Applied a median filter using the last three valid samples.
- Maintained a minimum sampling interval of 2 seconds.

## Error Handling
Invalid sensor readings and communication failures are detected and logged without stopping the main program.

## Output
Temperature and humidity readings are displayed through the Serial Monitor.

## Learning Outcome
Learned sensor interfacing, data validation, error handling and basic filtering techniques using ESP32.

## Screenshots
Refer to the images folder for implementation and testing screenshots.
