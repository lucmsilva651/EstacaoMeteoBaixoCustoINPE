#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_HTU21DF.h>
#include <Adafruit_BMP085.h>
#include <RTClib.h>

const int SD_CS_PIN = 10;
const char FILE_NAME[] = "dados.csv";
const char HEADER[] = "data_hora,temp_C,umid_pct,press_hPa";
const bool SET_RTC_TIME = false;
const bool TEST_MODE = false;
const unsigned long INTERVAL_SECONDS = TEST_MODE ? 10 : 600;
const int BUZZER_PIN = 8;
const unsigned int BUZZER_FREQUENCY = 2700;
const unsigned long BUZZER_DURATION = 10000;

Adafruit_HTU21DF htu;
Adafruit_BMP085 bmp;
RTC_DS3231 rtc;
unsigned long lastSlot = 0;

void setup() {
  Serial.begin(9600);

  if (!htu.begin()) Serial.println("HTU21D not found");
  if (!bmp.begin()) Serial.println("BMP180 not found");
  if (!rtc.begin()) Serial.println("RTC not found");

  if (SET_RTC_TIME) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD card failed");
  } else if (!SD.exists(FILE_NAME)) {
    File file = SD.open(FILE_NAME, FILE_WRITE);
    if (file) {
      file.println(HEADER);
      file.close();
    }
  }
}

void loop() {
  DateTime now = rtc.now();
  unsigned long slot = now.unixtime() / INTERVAL_SECONDS;
  bool due = TEST_MODE ? now.second() % 30 == 0 : now.minute() % 10 == 0;

  if (due && slot != lastSlot) {
    lastSlot = slot;

    float temperature = htu.readTemperature();
    float humidity = htu.readHumidity();
    float pressure = bmp.readPressure() / 100.0;

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("HTU21D read failed");
      return;
    }

    String line = now.timestamp() + "," + String(temperature, 2) + "," +
                  String(humidity, 2) + "," + String(pressure, 2);
    Serial.println(line);

    File file = SD.open(FILE_NAME, FILE_WRITE);
    if (file) {
      file.println(line);
      file.close();
      tone(BUZZER_PIN, BUZZER_FREQUENCY, BUZZER_DURATION);
    } else {
      Serial.println("SD write failed");
    }
  }

  delay(1000);
}