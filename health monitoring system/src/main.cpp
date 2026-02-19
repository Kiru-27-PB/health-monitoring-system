#include <Arduino.h>
#include <Wire.h>
#include "SSD1306Wire.h"
#include "MAX30105.h"
#include "heartRate.h"
#include <OneWire.h>
#include <DallasTemperature.h>

// ---------- PIN CONFIG ----------
#define PIN_SDA 21
#define PIN_SCL 22
#define ONE_WIRE_BUS 4      // DS18B20 DATA
#define LED_PIN 25          // LED
#define BUZZER_PIN 27       // Buzzer

// ---------- 🌡️ TEMP LIMITS (EDIT HERE) ----------
#define TEMP_LOW 25.0       // 🟢 NORMAL TEMP LOWER LIMIT
#define TEMP_HIGH 38.0      // 🔴 NORMAL TEMP UPPER LIMIT

// ---------- OLED ----------
SSD1306Wire display(0x3C, PIN_SDA, PIN_SCL);

// ---------- MAX30102 ----------
MAX30105 sensor;

// ---------- DS18B20 ----------
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);

// ---------- HEART RATE ----------
const byte RATE_SIZE = 4;
byte rates[RATE_SIZE];
byte rateSpot = 0;
long lastBeat = 0;
float beatsPerMinute;
int beatAvg = 0;

// ---------- ⏱️ TEMP TIMER (NON-BLOCKING) ----------
unsigned long lastTempRead = 0;
float tempC = 0;

void setup() {
    Serial.begin(115200);
    delay(200);

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    // I2C
    Wire.begin(PIN_SDA, PIN_SCL);

    // OLED
    display.init();
    display.flipScreenVertically();
    display.clear();
    display.setFont(ArialMT_Plain_16);
    display.drawString(0, 0, "Initializing...");
    display.display();
    delay(500);

    // ---------- DS18B20 SETUP ----------
    tempSensor.begin();

    // 🔥🔥 CRITICAL FIX: NON-BLOCKING TEMPERATURE 🔥🔥
    tempSensor.setResolution(9);              // Faster conversion
    tempSensor.setWaitForConversion(false);   // 🚫 DO NOT BLOCK LOOP

    // ---------- MAX30102 ----------
    if (!sensor.begin(Wire, I2C_SPEED_FAST)) {
        display.clear();
        display.drawString(0, 0, "MAX30102 Error");
        display.display();
        while (1);
    }

    sensor.setup();
    sensor.setPulseAmplitudeRed(0x3F);
    sensor.setPulseAmplitudeIR(0x3F);

    display.clear();
    display.display();
}

void loop() {

    // ---------- ❤️ HEART RATE ----------
    long irValue = sensor.getIR();

    if (irValue > 10000) {
        if (checkForBeat(irValue)) {

            long now = millis();
            long delta = now - lastBeat;
            lastBeat = now;

            beatsPerMinute = 60 / (delta / 1000.0);

            if (beatsPerMinute > 30 && beatsPerMinute < 220) {
                rates[rateSpot++] = (byte)beatsPerMinute;
                rateSpot %= RATE_SIZE;

                beatAvg = 0;
                for (byte i = 0; i < RATE_SIZE; i++)
                    beatAvg += rates[i];
                beatAvg /= RATE_SIZE;
            }
        }
    }

    // ---------- 🌡️ TEMPERATURE (NON-BLOCKING) ----------
    if (millis() - lastTempRead >= 1000) {   // Read once per second
        tempSensor.requestTemperatures();
        tempC = tempSensor.getTempCByIndex(0);
        lastTempRead = millis();
    }

    bool tempValid = (tempC != DEVICE_DISCONNECTED_C &&
                      tempC > 20.0 && tempC < 45.0);

    // ---------- 🚨 ALERT LOGIC ----------
    if (tempValid) {
        if (tempC >= TEMP_LOW && tempC <= TEMP_HIGH) {
            digitalWrite(LED_PIN, HIGH);   // 🟢 NORMAL → LED ON
            digitalWrite(BUZZER_PIN, LOW);
        } else {
            digitalWrite(LED_PIN, LOW);
            digitalWrite(BUZZER_PIN, HIGH); // 🔴 ABNORMAL → BUZZER ON
        }
    } else {
        digitalWrite(LED_PIN, LOW);
        digitalWrite(BUZZER_PIN, LOW);
    }

    // ---------- 🖥️ OLED DISPLAY ----------
    display.clear();
    display.setFont(ArialMT_Plain_16);
    display.drawString(0, 0, "Heart Rate");

    if (irValue <= 10000) {
        display.drawString(0, 30, "Place Finger");
    } 
    else {
        if (beatAvg > 0) {
            display.setFont(ArialMT_Plain_24);
            display.drawString(0, 30, String(beatAvg) + " BPM");
        } else {
            display.drawString(0, 30, "Measuring...");
        }
    }

    // 🌡️ Temperature on display
    display.setFont(ArialMT_Plain_10);
    display.drawString(0, 54, "Temp: " + String(tempC, 1) + " C");

    display.display();

    delay(20);   // ❤️ Fast loop needed for beat detection
}

