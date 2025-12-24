# ESP32-C3 OLED Clock with WiFi and NTP

This project displays a **real-time digital clock** on an OLED screen using the **ESP32-C3**, synchronized via **WiFi** with an **NTP server**. It shows hours, minutes, seconds, tenths of a second, date, day of the week, and WiFi status.

---

## Features

- Displays time with tenths of a second.
- Shows date (DD/MM/YYYY) and day of the week.
- Indicates WiFi connection status.
- Automatic time synchronization via NTP every 60 seconds.
- Automatic WiFi reconnection if disconnected.

---

## Required Components

- ESP32-C3
- 128x64 I2C OLED display (SSD1306-based)
- Jumper wires
- WiFi network access

---

## Libraries Used

- [Wire.h](https://www.arduino.cc/en/reference/wire) – I2C communication
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) – Graphics library for displays
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) – OLED driver
- [WiFi.h](https://www.arduino.cc/en/Reference/WiFi) – WiFi connectivity
- `time.h` – NTP time handling

---

## Pinout (ESP32-C3)

| Function | ESP32-C3 Pin |
|----------|--------------|
| SDA      | 0            |
| SCL      | 1            |
| RESET    | Not used (-1)|

> Pin numbers can be changed according to your hardware.

---

## WiFi Configuration

In the code, update `ssid` and `password` to match your network:

```cpp
const char* ssid = "tux";
const char* password = "YOUR_PASSWORD";
