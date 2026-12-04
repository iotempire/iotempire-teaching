// Module 5 lab - screen-mqtt
//
// The StickS3 has no user LED, so the screen is the output.
// Subscribe to <NODE_NAME>/led/set and fill the screen with the color named
// in the message ("red", "green", "blue", "yellow", "white", "off").
// Button A publishes <NODE_NAME>/button, so the reverse direction works too.
//
// Serial (115200) carries the boot trace and a heartbeat every 5 s:
//   pio device monitor

#include <Arduino.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <MQTT.h>
#include "secrets.h"

WiFiClient net;
MQTTClient mqtt(512);

unsigned long lastBeat = 0;
unsigned long lastMqttTry = 0;
unsigned long lastWifiTry = 0;
const uint16_t kBarHeight = 18;

void banner(const String &text) {
  M5.Display.fillRect(0, 0, M5.Display.width(), kBarHeight, TFT_BLACK);
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(2, 2);
  M5.Display.print(text);
}

void drawStatus() {
  char line[48];
  snprintf(line, sizeof(line), "wifi %s  mqtt %s",
           WiFi.status() == WL_CONNECTED ? "ok" : "..",
           mqtt.connected() ? "ok" : "..");
  banner(line);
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
  Serial.printf("[mqtt] %s = %s\n", topic.c_str(), payload.c_str());
  M5.Display.fillScreen(namedColour(payload));
  drawStatus();
}

void connectMqtt() {
  Serial.printf("[mqtt] connecting to %s:%d ...\n", MQTT_HOST, MQTT_PORT);
  if (mqtt.connect(NODE_NAME)) {
    mqtt.subscribe(String(NODE_NAME) + "/led/set");
    Serial.println("[mqtt] connected");
  } else {
    Serial.println("[mqtt] failed - broker down or wrong MQTT_HOST? retry in 10 s");
  }
  drawStatus();
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(2, 24);
  M5.Display.print("booting");

  Serial.begin(115200);
  delay(300);                             // let USB CDC settle
  Serial.println();
  Serial.println("[boot] screen-mqtt");
  Serial.printf("[boot] node %s, wifi %s, broker %s:%d\n",
                NODE_NAME, WIFI_SSID, MQTT_HOST, MQTT_PORT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  M5.Display.setTextSize(1);
  M5.Display.setCursor(2, 60);
  M5.Display.printf("wifi %s ...", WIFI_SSID);

  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 20000) {
    delay(250);
    M5.update();
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("[wifi] ok, ip %s, rssi %d, channel %d\n",
                  WiFi.localIP().toString().c_str(), WiFi.RSSI(), WiFi.channel());
    M5.Display.printf("\nip %s", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("[wifi] FAILED after 20 s - check SSID/password and that the AP is 2.4 GHz");
    M5.Display.printf("\nwifi FAILED - see monitor");
  }

  mqtt.begin(MQTT_HOST, MQTT_PORT, net);
  mqtt.onMessage(onMessage);
  lastMqttTry = millis();
  if (WiFi.status() == WL_CONNECTED) connectMqtt();
  drawStatus();
  Serial.println("[boot] running - open 'pio device monitor' for this log");
}

void loop() {
  M5.update();
  mqtt.loop();

  if (WiFi.status() != WL_CONNECTED && millis() - lastWifiTry > 10000) {
    lastWifiTry = millis();
    Serial.println("[wifi] reconnecting");
    WiFi.reconnect();
  }

  if (WiFi.status() == WL_CONNECTED && !mqtt.connected() &&
      millis() - lastMqttTry > 10000) {
    lastMqttTry = millis();
    connectMqtt();
  }

  if (M5.BtnA.wasPressed()) {
    Serial.println("[btn] A pressed");
    M5.Display.fillRect(0, 60, M5.Display.width(), 18, TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setCursor(2, 62);
    M5.Display.print("button A");
    if (mqtt.connected()) {
      mqtt.publish(String(NODE_NAME) + "/button", "pressed");
      Serial.println("[btn] published");
    } else {
      Serial.println("[btn] mqtt not connected - not published");
    }
  }

  if (millis() - lastBeat > 5000) {
    lastBeat = millis();
    Serial.printf("[alive] %lus wifi=%s mqtt=%s heap=%u\n",
                  millis() / 1000,
                  WiFi.status() == WL_CONNECTED ? "ok" : "down",
                  mqtt.connected() ? "ok" : "down",
                  ESP.getFreeHeap());
    drawStatus();
  }
  delay(10);
}
