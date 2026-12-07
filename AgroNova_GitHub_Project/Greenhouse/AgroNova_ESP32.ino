/*
 * AgroNova — IoT-Based Smart Greenhouse Monitoring and Control System
 * Team #8 (Section 58) — Galgotias University
 * Abhinav Pal (23SCSE1011615) | Aman Raj Parashar (23SCSE1012657) | Himanshi Chaudhary (23SCSE1011840)
 * Guide: Dr. S. Premkumar
 */
#include <DHT.h>
#include "control.h"

#define DHT_PIN   4
#define DHT_TYPE  DHT22
#define SOIL_PIN  34
#define LIGHT_PIN 35
#define PUMP_PIN  25
#define FAN_PIN   26
#define LAMP_PIN  27

DHT dht(DHT_PIN, DHT_TYPE);
State currentState;

void setup() {
  Serial.begin(115200);
  dht.begin();
  analogReadResolution(12);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(LAMP_PIN, OUTPUT);
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  float soil  = constrain(map(analogRead(SOIL_PIN), 3200, 1300, 0, 100), 0, 100);
  float light = constrain(map(analogRead(LIGHT_PIN), 0, 4095, 0, 100), 0, 100);

  currentState = decide(t, h, soil, light, currentState);

  digitalWrite(PUMP_PIN, currentState.pump ? HIGH : LOW);
  digitalWrite(FAN_PIN,  currentState.fan  ? HIGH : LOW);
  digitalWrite(LAMP_PIN, currentState.lamp ? HIGH : LOW);

  Serial.print("{\"temp\":"); Serial.print(t);
  Serial.print(",\"rh\":"); Serial.print(h);
  Serial.print(",\"soil\":"); Serial.print(soil);
  Serial.print(",\"light\":"); Serial.print(light);
  Serial.print(",\"pump\":"); Serial.print(currentState.pump ? 1 : 0);
  Serial.print(",\"fan\":"); Serial.print(currentState.fan ? 1 : 0);
  Serial.print(",\"lamp\":"); Serial.print(currentState.lamp ? 1 : 0);
  Serial.print(",\"valid\":"); Serial.print(currentState.valid ? 1 : 0);
  Serial.println("}");

  delay(2500);
}
