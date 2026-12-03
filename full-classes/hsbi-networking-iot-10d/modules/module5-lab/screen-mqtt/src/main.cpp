// Module 5 lab - screen-mqtt
//
// The StickS3 has no user LED, so the screen is the output.
// Subscribe to <NODE_NAME>/led/set and fill the screen with the colour named
// in the message ("red", "green", "blue", "yellow", "white", "off").
// Button A publishes <NODE_NAME>/button, so the reverse direction works too.

#include <Arduino.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <MQTT.h>
#include "secrets.h"

WiFiClient net;
MQTTClient mqtt(512);

void banner(const String &line) {
  M5.Display.fillRect(0, 0, M5.Display.width(), 26, TFT_BLACK);
  M5.Display.setCursor(2, 4);
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.print(line);
}

uint16_t namedColour(const String &name) {
  if (name == "red")    return TFT_RED;
  if (name == "green")  return TFT_GREEN;
  if (name == "blue")   return TFT_BLUE;
  if (name == "yellow") return TFT_YELLOW;
  if (name == "white")  return TFT_WHITE;
  return TFT_BLACK;                       // "off" and everything else
}

void onMessage(String &topic, String &payload) {
  Serial.printf("rx %s -> %s\n", topic.c_str(), payload.c_str());
  M5.Display.fillScreen(namedColour(payload));
  banner(String(NODE_NAME) + ": " + payload);
}

void ensureMqtt() {
  while (!mqtt.connected()) {
    banner("mqtt retry");
    if (mqtt.connect(NODE_NAME)) {
      mqtt.subscribe(String(NODE_NAME) + "/led/set");
      banner("mqtt ok");
    } else {
      delay(500);
    }
  }
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  banner("wifi ...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    M5.update();
  }
  Serial.printf("IP %s\n", WiFi.localIP().toString().c_str());
  banner(WiFi.localIP().toString());

  mqtt.begin(MQTT_HOST, MQTT_PORT, net);
  mqtt.onMessage(onMessage);
  ensureMqtt();
}

void loop() {
  mqtt.loop();
  M5.update();

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(500);
  }
  ensureMqtt();

  if (M5.BtnA.wasPressed()) {
    mqtt.publish(String(NODE_NAME) + "/button", "pressed");
    Serial.println("button A pressed");
  }
  delay(10);
}
