# Hardware Components – NFC-Based Access Control System

## 1. Main Components

| Component | Quantity | Function |
|---|---:|---|
| ESP32 DevKit V1 | 1 | Main controller |
| PN532 NFC Module V3 | 1 | NFC card detection |
| NTAG213 NFC Tags | 2 | Access credentials |
| SSD1306 OLED Display (128×64) | 1 | System status display |
| HL-52S Relay Module | 1 | Lock control simulation |
| Red LED | 1 | Indicates denied access |
| Green LED | 1 | Indicates granted access |
| Passive Buzzer | 1 | Acoustic feedback |
| 220 Ω or 330 Ω Resistors | 2 | LED current limitation |
| Jumper Wires | As required | Electrical connections |

## 2. Pin Connections

| Component | Pin | ESP32 Connection |
|---|---|---|
| PN532 | SDA | GPIO 21 |
| PN532 | SCL | GPIO 22 |
| PN532 | VCC | 3.3V |
| PN532 | GND | GND |
| OLED | SDA | GPIO 21 |
| OLED | SCL / SCK | GPIO 22 |
| OLED | VDD | 3.3V |
| OLED | GND | GND |
| Relay | IN1 | GPIO 23 |
| Relay | VCC | VIN / 5V |
| Relay | GND | GND |
| Red LED | Anode | GPIO 25 via resistor |
| Green LED | Anode | GPIO 26 via resistor |
| Buzzer | Positive (+) | GPIO 27 |
| Buzzer | Negative (-) | GND |

## 3. Communication

The PN532 NFC module and SSD1306 OLED display share the ESP32 I2C bus.

- SDA: GPIO 21
- SCL: GPIO 22

## 4. Electrical Notes

- The ESP32, NFC module, OLED and relay share a common ground.
- Each LED uses its own current-limiting resistor.
- The relay module is operated with an active-LOW control signal.
- The relay is used for low-voltage access-control simulation.

## 5. Safety

This is an educational prototype. The relay should not be connected directly to mains voltage or used as the sole protection mechanism for a real access-controlled door.
