# Day 5 – SensorBundle Documentation

## 1. Introduction

The DHT22 (AM2302) is a digital temperature and relative humidity sensor. It is interfaced with the ESP32 to monitor environmental conditions in a polyhouse.

The sensor communicates with the ESP32 using a single-wire digital communication protocol.

## 2. Hardware Connections

| DHT22 Pin | ESP32 Connection |
|---|---|
| VCC | 3.3 V |
| DATA | GPIO 4 |
| NC | Not connected |
| GND | GND |

A 10 kΩ pull-up resistor is connected between the DATA pin and 3.3 V.

## 3. SensorBundle Structure

SensorBundle is a structure used to group temperature and humidity readings along with their validity information.

It contains the following fields:

| Field | Description |
|---|---|
| temperature_c | Temperature in Celsius |
| humidity_pct | Relative humidity in percentage |
| temperatureValid | Indicates whether temperature is valid |
| humidityValid | Indicates whether humidity is valid |
| ok | Indicates whether the complete reading is valid |

## 4. Error Handling

The program uses error-handling techniques to ensure reliable sensor readings.

- Checks for NaN values using `isnan()`.
- Retries failed sensor readings up to three times.
- Logs failed attempts through the Serial Monitor.
- Checks whether temperature and humidity are within valid sensor ranges.
- Prevents invalid readings from entering the sample history.
- Retains previous valid samples when a reading fails.

## 5. Median Filtering

A median filter is used to reduce the effect of sudden unwanted changes in sensor readings.

The program stores the latest three successful temperature and humidity readings.

The median value is calculated by arranging the three values in ascending order and selecting the middle value.

This helps reject a single abnormal reading caused by electrical noise or sudden disturbances.

## 6. Sampling Interval

The DHT22 requires a minimum interval of approximately two seconds between readings.

The program uses a sampling interval of 2.5 seconds during normal operation to maintain reliable sensor communication.

## 7. Structured JSON Output

The sensor readings are printed in JSON format through the Serial Monitor.

Example:

```json
{
  "temperature_c": 30.1,
  "humidity_pct": 65.2,
  "ok": true
}
```

If the sensor reading fails, invalid values are represented as `null` and the status is set to `false`.

## 8. Applications

- Polyhouse climate monitoring.
- Greenhouse temperature monitoring.
- Environmental data collection.
- IoT-based agricultural monitoring.
- Remote temperature and humidity monitoring.

## 9. Conclusion

The DHT22 sensor was selected for temperature and humidity monitoring using ESP32. SensorBundle provides a structured way to store sensor readings and validity flags. Error handling and median filtering improve the reliability of the collected data.

The sensor data can be used for future integration with Nexforz IoT Lab and MQTT-based monitoring systems.
