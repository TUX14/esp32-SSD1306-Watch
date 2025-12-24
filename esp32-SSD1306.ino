#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include "time.h"

// OLED display dimensions
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_RESET -1

// I2C pins for ESP32-C3
#define SCL_PIN 1
#define SDA_PIN 0

// Initialize OLED display
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);

// WiFi configuration
const char* ssid = "tux";
const char* password = "YOUR_PASSWORD";

// NTP server configuration
const char* ntpServer = "pool.ntp.org";
const long gmtOffsetSec = -10800; // Brazil -3 hours
const int daylightOffsetSec = 0;

// Days of the week (without accents for compatibility)
const char* weekDays[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

// Synchronization variables
unsigned long lastSyncTime = 0;
const unsigned long syncInterval = 60000; // 60 seconds
unsigned long lastWiFiAttempt = 0;
const unsigned long wifiRetryInterval = 10000; // 10 seconds

void setup() {
  // Initialize I2C communication
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // Initialize OLED display
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  // First WiFi connection attempt
  WiFi.begin(ssid, password);

  // Configure NTP
  configTime(gmtOffsetSec, daylightOffsetSec, ntpServer);
  lastSyncTime = millis();
}

void loop() {
  unsigned long currentTime = millis();

  // --- Reconnect WiFi if disconnected every 10 seconds ---
  if (WiFi.status() != WL_CONNECTED && currentTime - lastWiFiAttempt >= wifiRetryInterval) {
    WiFi.begin(ssid, password);
    lastWiFiAttempt = currentTime;
  }

  // --- Sync NTP every 60 seconds if WiFi is connected ---
  if (WiFi.status() == WL_CONNECTED && currentTime - lastSyncTime >= syncInterval) {
    struct tm timeInfo;
    if (getLocalTime(&timeInfo)) {
      // Time successfully synchronized
    }
    lastSyncTime = currentTime;
  }

  // --- Update display every 100ms for tenth of second display ---
  static unsigned long lastDisplayUpdate = 0;
  if (currentTime - lastDisplayUpdate >= 100) {
    lastDisplayUpdate = currentTime;

    struct tm timeInfo;
    if (getLocalTime(&timeInfo)) {
      int hours = timeInfo.tm_hour;
      int minutes = timeInfo.tm_min;
      int seconds = timeInfo.tm_sec;
      int tenths = (currentTime / 100) % 10; // Tenths of a second

      int day = timeInfo.tm_mday;
      int month = timeInfo.tm_mon + 1; // tm_mon is 0-11
      int year = timeInfo.tm_year + 1900; // Years since 1900
      int weekday = timeInfo.tm_wday;

      display.clearDisplay();
      display.setTextColor(WHITE);

      int16_t x, y;
      uint16_t width, height;

      // --- Line 1: Centered time display ---
      display.setTextSize(2);
      String timeString = "";
      if (hours < 10) timeString += "0";
      timeString += String(hours) + ":";
      if (minutes < 10) timeString += "0";
      timeString += String(minutes) + ":";
      if (seconds < 10) timeString += "0";
      timeString += String(seconds) + ":";
      timeString += String(tenths);
      
      // Center the text
      display.getTextBounds(timeString, 0, 0, &x, &y, &width, &height);
      display.setCursor((OLED_WIDTH - width) / 2, 0);
      display.print(timeString);

      // --- Line 2: Centered date display ---
      display.setTextSize(1);
      String dateString = "";
      if (day < 10) dateString += "0";
      dateString += String(day) + "/";
      if (month < 10) dateString += "0";
      dateString += String(month) + "/";
      dateString += String(year);
      
      display.getTextBounds(dateString, 0, 0, &x, &y, &width, &height);
      display.setCursor((OLED_WIDTH - width) / 2, 25);
      display.print(dateString);

      // --- Line 3: Centered weekday display ---
      String weekdayString = String(weekDays[weekday]);
      display.getTextBounds(weekdayString, 0, 0, &x, &y, &width, &height);
      display.setCursor((OLED_WIDTH - width) / 2, 45);
      display.print(weekdayString);

      // --- WiFi indicator in bottom right corner ---
      String wifiStatus = (WiFi.status() == WL_CONNECTED) ? "WIFI:ON" : "WIFI:OFF";
      display.getTextBounds(wifiStatus, 0, 0, &x, &y, &width, &height);
      display.setCursor(OLED_WIDTH - width, OLED_HEIGHT - height);
      display.print(wifiStatus);

      display.display();
    }
  }
}