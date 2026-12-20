# Day 6 – Over-the-Air (OTA) Firmware Updates

## 1. Objective

The objective of Day 6 is to understand and implement Over-the-Air (OTA) firmware updates on the ESP32 using Wi-Fi. OTA allows firmware to be updated remotely without physically connecting the ESP32 to a computer using a USB cable.

This is particularly useful for IoT applications such as polyhouse monitoring systems, where sensor nodes may be installed in locations that are difficult to access.

## 2. Introduction

Over-the-Air (OTA) is a technique used to upload new firmware to an ESP32 through a wireless network.

Normally, firmware is uploaded using a USB cable. With OTA, the initial firmware is uploaded through USB, and subsequent firmware updates can be transferred over Wi-Fi.

The ArduinoOTA library provides the functionality required to receive firmware updates wirelessly.

## 3. Activities Performed

- Configured the ESP32 for OTA firmware updates.
- Set the device hostname as `polyhouse-node-01`.
- Enabled password protection for secure OTA access.
- Selected an OTA-compatible partition scheme with two application slots.
- Performed the initial firmware upload using USB.
- Configured and tested wireless firmware uploading through Arduino IDE Network Port.
- Studied the concept of OTA rollback and recovery.
- Explored the interaction between OTA updates and ESP32 deep sleep.

## 4. OTA Working Principle

The OTA update process involves the following steps:

1. The ESP32 is initially programmed using a USB connection.
2. The ESP32 connects to a Wi-Fi network.
3. ArduinoOTA starts listening for firmware update requests.
4. The computer detects the ESP32 through the Arduino IDE Network Port.
5. A new firmware version is selected and uploaded wirelessly.
6. The ESP32 receives and writes the firmware to the inactive application partition.
7. The device restarts and runs the updated firmware.

## 5. OTA Security

Password protection is enabled to prevent unauthorized devices from uploading firmware.

Important security considerations:

- Unprotected OTA access may allow unauthorized firmware uploads.
- Unsigned firmware images may be modified by an attacker.
- Devices exposed to an untrusted LAN may be vulnerable to unauthorized access.
- Production systems should use firmware signing and secure update verification.
- Wi-Fi credentials and OTA passwords must be stored securely.

## 6. Dual Partition and Rollback

An OTA-compatible partition scheme contains two application slots, commonly referred to as OTA_0 and OTA_1.

The ESP32 can run the existing firmware while writing a new firmware version to the inactive partition.

If the new firmware fails during boot validation, a configured rollback mechanism can return the device to the previous working firmware.

Rollback requires the appropriate bootloader configuration and application validation logic. It should not be assumed to work automatically in every Arduino configuration.

## 7. Deep Sleep and OTA Interaction

Deep sleep helps reduce power consumption in battery-operated IoT devices.

A polyhouse monitoring node may follow this sequence:

1. Wake up from deep sleep.
2. Read temperature and humidity from the sensor.
3. Connect to Wi-Fi and upload sensor data.
4. Remain awake for OTA availability when required.
5. Enter deep sleep for approximately 55 seconds.

OTA operations must finish before entering deep sleep. The device should remain awake while receiving and processing firmware updates.

## 8. Applications

- Remote maintenance of polyhouse monitoring nodes.
- Wireless firmware updates for agricultural IoT devices.
- Updating distributed sensor networks.
- Reducing the need for physical access to installed devices.

## 9. Conclusion

On Day 6, the concept and working of Over-the-Air firmware updates for ESP32 were studied. The use of ArduinoOTA, password protection, dual application partitions, rollback mechanisms and deep sleep interaction was explored.

OTA provides a convenient method for maintaining remote IoT devices and reducing the need for repeated physical connections.
