# OTA Security Policy

## 1. Purpose

This document describes the security measures required for Over-the-Air (OTA) firmware updates in ESP32-based polyhouse monitoring nodes.

OTA allows firmware to be updated wirelessly without physically connecting the device to a computer. Since these devices may be installed in remote locations, proper security measures are important.

## 2. Lab Environment Requirements

During development and testing, the following security practices should be followed:

- Enable password protection for ArduinoOTA.
- Use a trusted Wi-Fi network for firmware updates.
- Avoid performing OTA updates over public Wi-Fi.
- Keep the OTA password confidential.
- Verify that the correct ESP32 device is selected before uploading firmware.
- Monitor the serial output during testing.

## 3. Production Environment Requirements

For real-world deployment, additional security measures are necessary:

- Use digitally signed firmware images.
- Verify firmware authenticity before installation.
- Use secure communication channels such as HTTPS.
- Protect Wi-Fi credentials and device authentication keys.
- Prevent unauthorized access to the OTA update interface.
- Maintain a recovery mechanism in case an update fails.
- Use secure boot and flash encryption where supported and appropriately configured.

## 4. Security Risks

### A. Unsigned Firmware
Unsigned firmware may be modified by an attacker and uploaded to the device.

### B. Unauthorized LAN Access
An attacker connected to the same local network may attempt to access an unprotected OTA interface.

### C. Weak Passwords
Weak or exposed OTA passwords may allow unauthorized firmware updates.

### D. Interrupted Updates
Power failure or network interruption during an update may cause firmware installation problems.

## 5. Lab vs Production Comparison

| Lab Testing | Production Deployment |
|---|---|
| OTA password protection | Strong device authentication |
| Trusted Wi-Fi network | Secure network communication |
| Manual firmware upload | Verified firmware updates |
| Basic testing | Firmware signature verification |
| Serial monitoring | Secure logging and recovery |

## 6. Conclusion

OTA updates make remote maintenance of ESP32 devices easier. However, security is essential to prevent unauthorized firmware installation.

Password protection is useful during laboratory testing, but production systems should additionally implement signed firmware verification, secure communication, secure boot and suitable recovery mechanisms.
