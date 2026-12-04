// Module 5 lab - espnow-receiver
//
// Receives the frame and shows it. With BRIDGE 1 it also republishes the frame
// to MQTT and subscribes to "espnow/button", so the same button press arriving
// over MQTT can be compared with the ESP-NOW frame:
//   green = the frame arrived over ESP-NOW
//   blue  = the press arrived over MQTT
//
// The MAC of this board is printed on its screen and on the serial port.
// That is the value that goes into PEER_MAC on the sender.
//
// If no AP answers within 20 s, the sketch runs ESP-NOW on FALLBACK_CHANNEL -
// that is the test path without a router. Set BRIDGE 0 for that test so no
// MQTT connect is attempted at all.

#define BRIDGE 1        // 0 = ESP-NOW only, 1 = also bridge to MQTT

#include <Arduino.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_now.h>
#include "secrets.h"

#if BRIDGE
#include <MQTT.h>
WiFiClient net;
MQTTClient mqtt(512);
#endif

typedef struct {
  uint32_t seq;
  uint8_t  pressed;
  uint8_t  pad[3];
  float    celsius;
} msg_t;

static const uint8_t FALLBACK_CHANNEL = 1;   // both boards must use the same one

msg_t last;
volatile bool fresh = false;
volatile uint32_t frames = 0;

// arduino-esp32 2.x callback signature (the platform is pinned to 6.12.0).
void onRecv(const uint8_t *mac, const uint8_t *data, int len) {
  if (len != (int)sizeof(msg_t)) return;
  memcpy(&last, data, sizeof(msg_t));
  fresh = true;
  frames++;
}

void show(const msg_t &m) {
  M5.Display.fillScreen(TFT_GREEN);
  M5.Display.setTextColor(TFT_BLACK, TFT_GREEN);
  M5.Display.setCursor(2, 2);
  M5.Display.printf("ESPNOW #%lu\npressed %u\ntemp %.1f",
                    (unsigned long)m.seq, m.pressed, m.celsius);
}

#if BRIDGE
void onMqtt(String &topic, String &payload) {
  M5.Display.fillScreen(TFT_BLUE);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLUE);
  M5.Display.setCursor(2, 2);
  M5.Display.print(String("MQTT ") + payload);
}

void ensureMqtt() {
  if (mqtt.connected()) return;
  if (WiFi.status() != WL_CONNECTED) return;
  static unsigned long lastTry = 0;
  if (millis() - lastTry < 10000) return;
  lastTry = millis();
  if (mqtt.connect(NODE_NAME)) {
    mqtt.subscribe("espnow/button");
    Serial.println("[mqtt] connected");
  } else {
    Serial.println("[mqtt] failed - retry in 10 s");
  }
}
#endif

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(2, 2);
  M5.Display.print("wifi ...");
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 20000) {
    delay(200);
    M5.update();
  }
  if (WiFi.status() != WL_CONNECTED) {
    // No AP reachable: ESP-NOW still works on a fixed channel. Do not retry
    // Wi-Fi later - a late join would move the radio off this channel.
    WiFi.disconnect();
    esp_wifi_set_channel(FALLBACK_CHANNEL, WIFI_SECOND_CHAN_NONE);
    Serial.printf("no wifi - espnow on fixed channel %u\n", FALLBACK_CHANNEL);
  }

  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(2, 2);
  M5.Display.printf("receiver\nMAC %s\nch %d", WiFi.macAddress().c_str(), WiFi.channel());
  Serial.printf("receiver MAC %s channel %d\n",
                WiFi.macAddress().c_str(), WiFi.channel());

  if (esp_now_init() != ESP_OK) {
    Serial.println("esp_now_init failed");
    M5.Display.print("\nespnow FAIL");
  }
  esp_now_register_recv_cb(onRecv);

#if BRIDGE
  mqtt.begin(MQTT_HOST, MQTT_PORT, net);
  mqtt.onMessage(onMqtt);
  if (WiFi.status() == WL_CONNECTED) {
    unsigned long started = millis();
    while (!mqtt.connect(NODE_NAME) && millis() - started < 10000) delay(500);
    if (mqtt.connected()) mqtt.subscribe("espnow/button");
  }
  Serial.printf("mqtt %s\n", mqtt.connected() ? "ok" : "down");
#endif
}

void loop() {
#if BRIDGE
  mqtt.loop();
  ensureMqtt();
#endif
  M5.update();

  static unsigned long lastBeat = 0;
  if (millis() - lastBeat > 5000) {
    lastBeat = millis();
#if BRIDGE
    const char *mq = mqtt.connected() ? "ok" : "down";
#else
    const char *mq = "off";
#endif
    Serial.printf("[alive] %lus wifi=%s frames=%lu mqtt=%s\n",
                  millis() / 1000,
                  WiFi.status() == WL_CONNECTED ? "ok" : "down",
                  (unsigned long)frames, mq);
  }

  if (!fresh) {
    delay(5);
    return;
  }

  msg_t m;
  memcpy(&m, (const void *)&last, sizeof(m));
  fresh = false;
  show(m);
  Serial.printf("recv #%lu pressed=%u temp=%.1f\n",
                (unsigned long)m.seq, m.pressed, m.celsius);

#if BRIDGE
  char json[96];
  snprintf(json, sizeof(json), "{\"seq\":%lu,\"pressed\":%u,\"celsius\":%.1f}",
           (unsigned long)m.seq, m.pressed, m.celsius);
  mqtt.publish(String(NODE_NAME) + "/espnow", json);
#endif
}
