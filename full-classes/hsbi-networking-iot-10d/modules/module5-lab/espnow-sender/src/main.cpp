// Module 5 lab - espnow-sender
//
// Every second: send a counter to the receiver's MAC over ESP-NOW.
// On button A: send immediately, and publish the same press to
// "espnow/button" over MQTT. The receiver turns green for the ESP-NOW frame
// and blue for the MQTT message, so the two paths can be compared.
//
// The board joins the pod Wi-Fi on purpose: ESP-NOW and Wi-Fi share one radio,
// so both boards sit on the same channel only because they use the same AP.
// If no AP answers within 20 s, the sketch runs ESP-NOW on FALLBACK_CHANNEL
// instead - that is the test path when there is no router on the desk.

#include <Arduino.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_now.h>
#include <MQTT.h>
#include "secrets.h"

typedef struct {
  uint32_t seq;
  uint8_t  pressed;
  uint8_t  pad[3];
  float    celsius;
} msg_t;

static const uint8_t PEER[6] = PEER_MAC;
static const uint8_t FALLBACK_CHANNEL = 1;   // both boards must use the same one
WiFiClient net;
MQTTClient mqtt(256);
msg_t out = {0, 0, {0, 0, 0}, 21.5f};
char clientId[32];      // "<NODE_NAME>-tx" as a C string

// esp_now_send() only queues the frame. Publishing over MQTT at the same moment
// puts a TCP packet on the shared radio, and the ESP-NOW frame was lost on
// almost every press. So the press is published only after this callback.
volatile bool sendDone = false;
void onSent(const uint8_t *mac, esp_now_send_status_t status) { sendDone = true; }

void line(const String &text) {
  M5.Display.setCursor(2, 2);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setTextSize(1);
  M5.Display.print(text + "                ");
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Display.fillScreen(TFT_BLACK);
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  line("wifi ...");
  unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 20000) {
    delay(200);
    M5.update();
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("sender MAC %s channel %d\n", WiFi.macAddress().c_str(), WiFi.channel());
  } else {
    // No AP reachable: ESP-NOW still works on a fixed channel. Do not retry
    // Wi-Fi later - a late join would move the radio off this channel.
    WiFi.disconnect();
    esp_wifi_set_channel(FALLBACK_CHANNEL, WIFI_SECOND_CHAN_NONE);
    Serial.printf("no wifi - espnow on fixed channel %u, MAC %s\n",
                  FALLBACK_CHANNEL, WiFi.macAddress().c_str());
    line("no wifi ch1");
  }

  if (esp_now_init() != ESP_OK) {
    Serial.println("esp_now_init failed");
    line("espnow FAIL");
  }
  esp_now_register_send_cb(onSent);
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, PEER, 6);
  peer.channel = 0;                 // 0 = the current Wi-Fi channel
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("esp_now_add_peer failed");
    line("peer FAIL");
  }

  mqtt.begin(MQTT_HOST, MQTT_PORT, net);
  snprintf(clientId, sizeof(clientId), "%s-tx", NODE_NAME);
  Serial.println("[boot] espnow-sender");
  if (WiFi.status() == WL_CONNECTED) {
    unsigned long started = millis();
    while (!mqtt.connect(clientId) && millis() - started < 10000) {
      delay(500);
    }
  }
  if (mqtt.connected()) line("ready");
  else if (WiFi.status() == WL_CONNECTED) line("mqtt down");
}

void loop() {
  mqtt.loop();
  M5.update();

  static unsigned long lastSend = 0;
  static unsigned long lastMqttTry = 0;
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected() &&
      millis() - lastMqttTry > 5000) {
    lastMqttTry = millis();
    mqtt.connect(clientId);
  }

  out.pressed = 0;
  if (M5.BtnA.wasPressed()) {
    out.pressed = 1;
    sendDone = false;               // before the frame is queued
    Serial.println("button: espnow + mqtt");
  }

  if (out.pressed || millis() - lastSend > 1000) {
    lastSend = millis();
    out.seq++;
    esp_now_send(PEER, (uint8_t *)&out, sizeof(out));
    Serial.printf("sent #%lu pressed=%u\n", (unsigned long)out.seq, out.pressed);
  }

  // Publish the press once the ESP-NOW frame is out (at most 100 ms later).
  static unsigned long pressAt = 0;
  if (out.pressed) pressAt = millis();
  if (pressAt && (sendDone || millis() - pressAt > 100)) {
    pressAt = 0;
    mqtt.publish("espnow/button", "pressed");
  }

  static unsigned long lastBeat = 0;
  if (millis() - lastBeat > 5000) {
    lastBeat = millis();
    Serial.printf("[alive] %lus wifi=%s mqtt=%s ch=%d sent=%lu\n",
                  millis() / 1000,
                  WiFi.status() == WL_CONNECTED ? "ok" : "down",
                  mqtt.connected() ? "ok" : "down",
                  WiFi.channel(), (unsigned long)out.seq);
  }
  delay(10);
}
