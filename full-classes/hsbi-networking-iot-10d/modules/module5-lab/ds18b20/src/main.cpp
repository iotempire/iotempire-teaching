// Module 5 lab - ds18b20 (stretcher)
//
// Read a DS18B20 on the Grove port and publish it as <NODE_NAME>/temp.
// Wiring (the instructor solders this): Grove yellow = data = GPIO9,
// Grove black = GND, 4.7 kOhm between data and the sensor supply.
// Power the sensor from 3.3 V - a data line pulled to 5 V can damage the S3.

#include <Arduino.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <MQTT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "secrets.h"

#define ONE_WIRE_PIN 9        // Grove yellow on the StickS3

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature sensors(&oneWire);
WiFiClient net;
MQTTClient mqtt(256);

void ensureMqtt() {
  if (mqtt.connected()) return;
  if (mqtt.connect(NODE_NAME)) mqtt.subscribe(String(NODE_NAME) + "/set");
}

void show(float celsius, const char *state) {
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(2, 2);
  if (celsius <= -100) {
    M5.Display.printf("%s\nno sensor on GPIO%d", state, ONE_WIRE_PIN);
  } else {
    M5.Display.printf("%s\n%.2f C", state, celsius);
  }
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);
  Serial.begin(115200);

  sensors.begin();
  Serial.printf("1-Wire devices: %d\n", sensors.getDeviceCount());

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  show(-127, "wifi ...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    M5.update();
  }
  mqtt.begin(MQTT_HOST, MQTT_PORT, net);
  ensureMqtt();
}

void loop() {
  mqtt.loop();
  ensureMqtt();
  M5.update();

  sensors.requestTemperatures();              // blocks ~750 ms at 12 bit
  float celsius = sensors.getTempCByIndex(0);
  show(celsius, mqtt.connected() ? "mqtt ok" : "mqtt down");

  if (celsius > -100) {
    char payload[16];
    snprintf(payload, sizeof(payload), "%.2f", celsius);
    mqtt.publish(String(NODE_NAME) + "/temp", payload);
    Serial.printf("temp %.2f\n", celsius);
  }
  delay(2000);
}
