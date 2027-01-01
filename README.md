# NFC-Based Access Control System

An embedded access control prototype based on NFC technology and the ESP32 microcontroller.

## 1. Project Overview

This project implements an electronic access control system using NFC cards. The system reads the UID of an NFC card and checks whether it matches one of the authorized identifiers stored in the local configuration.

Depending on the result, the system grants or denies access and provides visual and acoustic feedback.

The project was developed as a practical embedded systems project to explore NFC communication, microcontroller programming, hardware integration and basic access control mechanisms.

## 2. System Features

- NFC card detection and UID verification
- Authorization of predefined NFC cards
- Automatic access denial for unknown cards
- Relay-based door-lock control
- Automatic relocking after five seconds
- OLED display for system status
- Red and green LED indicators
- Acoustic feedback using a passive buzzer

## 3. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| PN532 NFC Module | NFC card detection and reading |
| NTAG213 NFC Tags | Access credentials |
| SSD1306 OLED Display | Status information |
| HL-52S Relay Module | Lock control simulation |
| Red LED | Access denied / locked |
| Green LED | Access granted / unlocked |
| Passive Buzzer | Acoustic feedback |

## 4. System Architecture

The ESP32 acts as the central controller.

1. The PN532 reads the NFC card UID.
2. The ESP32 compares the UID with the authorized identifiers.
3. If the card is authorized, the relay is activated and the green LED lights up.
4. The OLED displays the access-granted message.
5. After five seconds, the relay returns to its locked state.
6. If the card is unknown, access remains denied and the red LED lights up.

## 5. Technologies Used

- C++ / Arduino Framework
- ESP32
- NFC / RFID
- I2C communication
- Adafruit PN532 Library
- Adafruit SSD1306 Library
- Embedded systems programming

## 6. Repository Structure

```text
NFC-ARDUINO/
├── src/
│   ├── NFC_Access_Control.ino
│   ├── secrets.example.h
│   └── README.md
├── hardware/
│   └── README.md
├── docs/
│   └── README.md
├── media/
│   └── README.md
├── .gitignore
└── README.md
```

## 7. Configuration

The actual NFC card identifiers are intentionally excluded from this public repository.

To configure the project locally:

1. Copy `src/secrets.example.h`.
2. Rename the copy to `secrets.h`.
3. Replace the example UID values with the identifiers of your own NFC cards.
4. Keep `src/secrets.h` private. It is excluded through `.gitignore`.

## 8. Security Considerations

This project is an educational prototype.

UID-based authorization alone does not provide strong security because NFC card identifiers can potentially be copied or emulated.

The prototype should therefore not be used as the sole security mechanism for a real access-controlled facility.

A production implementation would require stronger authentication, secure credential management and additional protection mechanisms.

## 9. Project Documentation

Additional documentation, hardware information and project media are available in the corresponding repository folders.

## 10. Author

**ESDRAS TCHANA GUFO**


## 11. Project Gallery

### Complete System

![Complete NFC access control prototype](media/photos/01_Gesamtaufbau.webp)

### System Operation

| Access Denied | Access Granted | Waiting for Card |
|---|---|---|
| ![Access denied](media/photos/02_Zugriff_verweigert.webp) | ![Access granted](media/photos/03_Zugriff_erlaubt.webp) | ![Waiting screen](media/photos/04_Bereit_zur_Karte.webp) |

### Hardware Components

| PN532 NFC Module | ESP32 Controller |
|---|---|
| ![PN532](media/photos/05_PN532_Modul.webp) | ![ESP32](media/photos/06_ESP32_Controller.webp) |

| Wiring Overview | Relay Module | LED Connections |
|---|---|---|
| ![Wiring](media/photos/07_Verdrahtung_Seitenansicht.webp) | ![Relay](media/photos/08_Relaismodul.webp) | ![LEDs](media/photos/09_LED_Anschluss.webp) |


Embedded Systems | Cybersecurity | Information Technology

GitHub: [esdras-key](https://github.com/esdras-key)
