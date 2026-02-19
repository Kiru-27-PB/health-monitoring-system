// #include <Arduino.h>
// #include <Wire.h>
// #include "SSD1306Wire.h"
// #include "MAX30105.h"
// #include "heartRate.h"

// // ----- PIN CONFIG -----
// #define PIN_SDA 21
// #define PIN_SCL 22

// // ----- OLED DISPLAY -----
// SSD1306Wire display(0x3C, PIN_SDA, PIN_SCL);

// // ----- MAX30102 SENSOR -----
// MAX30105 sensor;

// // Heart rate variables
// const byte RATE_SIZE = 4;
// byte rates[RATE_SIZE];
// byte rateSpot = 0;

// long lastBeat = 0;
// float beatsPerMinute;
// int beatAvg = 0;

// void setup() {
//     Serial.begin(115200);
//     delay(200);

//     // I2C Start
//     Wire.begin(PIN_SDA, PIN_SCL);

//     // OLED Init
//     display.init();
//     display.flipScreenVertically();
//     display.clear();
//     display.setFont(ArialMT_Plain_16);
//     display.drawString(0, 0, "MAX30102");
//     display.drawString(0, 20, "Initializing...");
//     display.display();
//     delay(500);

//     // MAX30102 Init
//     if (!sensor.begin(Wire, I2C_SPEED_FAST)) {
//         Serial.println("MAX30102 NOT FOUND");
//         display.clear();
//         display.drawString(0, 0, "Sensor Error!");
//         display.display();
//         while (1);
//     }

//     // ---- Sensor Configuration ----
//     sensor.setup();  // Default recommended config
//     sensor.setPulseAmplitudeRed(0x3F);
//     sensor.setPulseAmplitudeIR(0x3F);

//     Serial.println("MAX30102 Ready!");
//     display.clear();
//     display.display();
// }

// void loop() {
//     long irValue = sensor.getIR();  // IR reading

//     if (irValue > 10000) {  // Finger detection threshold
//         if (checkForBeat(irValue)) {

//             long now = millis();
//             long delta = now - lastBeat;
//             lastBeat = now;

//             beatsPerMinute = 60 / (delta / 1000.0);

//             if (beatsPerMinute > 30 && beatsPerMinute < 220) {
//                 rates[rateSpot++] = (byte)beatsPerMinute;
//                 rateSpot %= RATE_SIZE;

//                 beatAvg = 0;
//                 for (byte x = 0; x < RATE_SIZE; x++)
//                     beatAvg += rates[x];

//                 beatAvg /= RATE_SIZE;
//             }
//         }
//     }

//     // ----- DISPLAY UPDATE -----
//     display.clear();
//     display.setFont(ArialMT_Plain_16);
//     display.drawString(0, 0, "Heart Rate");

//     if (irValue <= 10000) {
//         display.drawString(0, 30, "Place Finger");
//         beatAvg = 0;
//     } else {
//         display.setFont(ArialMT_Plain_24);
//         display.drawString(0, 30, String(beatAvg) + " BPM");
//     }

//     display.display();
//     delay(20);
// }

