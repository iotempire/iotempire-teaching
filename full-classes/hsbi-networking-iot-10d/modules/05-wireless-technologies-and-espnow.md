# Module 5 – Wireless Technologies & ESP-NOW Micro-Networking

[← Back to Module 4](./04-mqtt-and-integration.md) | [Quick module index](./00-index.md) | [Next: Module 6 →](./06-industrial-protocols-and-bridging.md)

**Course placement:** Fri 2026-12-04 - the wireless day. You choose a radio from the published numbers, then measure one difference yourself by bridging ESP-NOW into MQTT. Four rounds, **one source each**. Everything to *study* is in the [appendix](#-appendix-b---the-study).

## 🧑‍🏫 Ask the prof

This class is an experiment, and it says so. The curriculum is being modernized while AI changes education faster than any syllabus can follow, and companies increasingly expect graduates to "do AI first" - or only. We deliberately go the other way: first understand the system and the packet, then use AI as a tool whose answers you verify. That is why some days are rougher than a polished course, and why a thing that breaks and can be explained is worth more here than a script that runs.

Bring your questions, especially the constructive ones. Some will be answered at the blackboard in the spirit of Feynman's open lectures - drawing, admitting what I do not know, and looking it up in front of you. The point is not that the instructor has memorized the stack; it is that a human is in the room with you, and that building a learning environment is a fickle thing that takes a lot of experimentation. Write what stays open in `## Study log`; unanswered questions are the real syllabus.

And remember what the goals are: you have to prove the **learning goals**, not finish the tasks. If a task feels convoluted, negotiate a different one; unfinished exploration with your logs and doubts counts as evidence. The full rule is in [How tasks and evidence work](./00-index.md#how-tasks-and-evidence-work).

## 🎯 Learning Goals

1. Place the bands and their costs: 2.4 GHz vs sub-GHz, range, duty cycle, interference.
2. Choose a radio per greenhouse job and defend each choice in one sentence.
3. Send ESP-NOW frames and name what the stack skipped.
4. Bridge ESP-NOW into MQTT and measure the difference against Wi-Fi/MQTT.

**⬇︎ ===== DRAFT BOUNDARY - content below is a provisional draft ===== ⬇︎**

## 📖 The Challenge - The Greenhouse With Too Many Radios

**Klimapark GmbH** runs polytunnels. Agronomist **Dr. Elif Kaya** wants soil moisture and temperature in three tunnels, a gate controller at the far end, and a battery button for the night crew. The first proposal uses Wi-Fi for everything: the far nodes drop out, the button eats a coin cell in a week, the gate reacts in seconds.

Operations manager **Tobias Kern** asks the question the module is built on: *"Which radio fits each job - and what does it cost in range, latency, power and payload?"*

**Done when you can show:** a trade-off matrix with one justified choice per job · a raw ESP-NOW exchange with both MACs · an ESP-NOW → MQTT bridge that publishes to your broker · two measured numbers with the method behind them.

**Constraints.** 2 nodes + 1 router per pod. ESP-NOW and Wi-Fi share the radio: same channel, or the bridge hears nothing. Payload ≤ 250 bytes. No association, no DHCP, no TCP on the ESP-NOW path. Coordinate channels with the other pods.

## 🧭 How it runs

TODO: instead of confusing rounds and studio - just the questions they need to answer

| # | Round | You produce | Discuss |
|---|---|---|---|
| 1 | **Choose the radio** | Matrix + one sentence per job | "Which radio for the gate, which for the button?" |
| 2 | **Send a raw frame** | Two MACs, serial output both sides | "What did ESP-NOW skip?" |
| 3 | **Bridge to MQTT** | A frame arriving as an MQTT message | "Where does the frame become an MQTT message?" |
| 4 | **Measure the difference** | Two measured numbers + method | "What did you measure, and what did it cost?" |
| ◇ | **Capture the air** | One ESP-NOW frame as pcap | "Where did reliability go?" | TODO: why as pcap - just capture it - why does that need anything special - just another esp?

The order is a suggestion. If the bridge node refuses the channel, fix the channel before the code. TODO: which channel? - maybe this comment can be completely deleted

## The Studio TODO: just task 1?

### ★ Round 1 - Choose the radio

- Four jobs: soil moisture in a tunnel, the far gate, the coin-cell button, an indoor temperature node. TODO: that is nice - but coudl maybe be easier structured
- Fill the matrix, then write **one sentence per job** naming the constraint that decided it. TODO: maybe merge in the four jobs?
- Mark the numbers you could not verify - that column is worth more than a confident table. TODO: rephrase "that column is worth more than a confident table."

| Technology | Band | Typical range | Payload | Latency | Power |
|---|---|---|---|---|---|
| Wi-Fi | 2.4 / 5 GHz | 30–50 m | 1500 B | 5–50 ms | 100–300 mA |
| BLE | 2.4 GHz | 10–30 m | 20–250 B | 10–100 ms | 10–20 mA |
| LoRaWAN | 868 MHz (EU) | 2–15 km | 51–222 B | 1–10 s | 30–50 mA |
| ESP-NOW | 2.4 GHz | 50–100 m | 250 B | < 2 ms | ~100 mA, µs-long |

**Source (verified 2026-11-30):** [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle) - the ETSI sub-band limits that make sub-GHz a rationed resource (sub-band M, 868.0–868.6 MHz, is 1 %).

**Discuss:** show the matrix. *"Which radio for the gate, and which for the button?"*

### ★ Round 2 - Send a raw frame

- Print both MACs (snippet in [Appendix A](#-appendix-a---reference-sketches)).
- Sender: `esp_now_init` → add the peer → send a struct.
- Receiver: `esp_now_register_recv_cb` → print the payload.
- Then break it three ways: forget `add_peer`, put the two nodes on different channels, send 300 bytes. Note the error you get each time.

**Source (verified 2026-11-30):** [ESP-IDF - ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - the frame format, the peer list, `ESP_ERR_ESPNOW_CHAN` (the error you will meet in Round 3), and the rule that the receive callback runs in the Wi-Fi task and must not block.

**Discuss:** *"What did ESP-NOW skip?"*

### ★ Round 3 - Bridge to MQTT

- Bridge node joins the pod Wi-Fi; read its channel.
- On receive: copy the frame to a global and publish from `loop()` - the radio callback is not the place to wait for a broker.
- Verify: `mosquitto_sub -h 192.168.14.1 -v -t 'espnow/#'`.
- Try to break it: change the router's channel, or move the sender to another one. What do you see on each side?

**Source (verified 2026-11-30):** [arduino-mqtt (lwmqtt) - ESP32 example](https://github.com/256dpi/arduino-mqtt) - the maintained MQTT client. PubSubClient, the older default in tutorials, is unmaintained since 2026 and caps a packet at 256 B - about one ESP-NOW payload including the topic.

**Discuss:** *"Where does the frame become an MQTT message?"*

### ★ Round 4 - Measure the difference

- Button on A drives an LED on B over ESP-NOW. Measure press → light (phone slow-motion, logic analyser, or serial timestamps - **state the method**).
- Same action over Wi-Fi/MQTT: button → broker → bridge/dashboard → LED.
- Repeat with the class traffic on. Two numbers, one sentence on what the Wi-Fi path added.
- What you just measured is **latency** - physical press to physical reaction. The number is only as good as the method behind it.

**Source (verified 2026-11-30):** [MetaGeek - Why channels 1, 6 and 11](https://www.metageek.com/training/resources/why-channels-1-6-11) - why the channel you share is the variable you are measuring (page updated 2025-08, now under Oscium).

**Discuss:** *"What did you measure, and what did it cost?"*

### ◇ Stretch - Capture the air

Flash a sniffer to a third ESP32, capture while Round 2 sends, find your frame. Answer: where did reliability go? Recipe: [Appendix C](#-appendix-c---sniffer-recipe).

## Ask an LLM - then verify

Treat every answer as a claim to test against your radios.

- "Compare ESP-NOW, BLE and LoRaWAN for a coin-cell button that must work for a year. Which numbers change if it reports every 15 minutes?"
- "What exactly does a Wi-Fi station do between power-on and its first sensor byte - and which of those steps does ESP-NOW skip?"
- "My ESP-NOW bridge publishes nothing although the receiver prints frames. What are the three most likely causes?"

Wrong, vague or over-confident answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Collect the odd bits in `## Study log` and say them out loud - a frame that arrived twice, a channel that moved by itself, a latency number that was a timer artefact.

## ✅ Evidence

1. The matrix and the four sentences. 2. Both MACs and the serial output. 3. The bridge flow and the MQTT message. 4. Two latency numbers, the method, one sentence on the difference. 5. *Optional:* the pcap and the reliability answer.

## 📚 Resources

One verified primary source per round, checked 2026-11-30. If a link rots, say so in `## Study log` - that is a finding, not an excuse.

**Watch - two questions in your log.** [Getting Started with ESP-NOW (Random Nerd Tutorials)](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) - written tutorial with a video; the sender/receiver pair is the same shape as Appendix A. *While watching:* (1) Which steps does ESP-NOW skip compared with joining Wi-Fi? (2) Why must both boards sit on the same channel?

- [ESP-IDF - ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - frames, peers, channel rules, v1.0/v2.0 sizes, callback rules (Rounds 2–3).
- [arduino-mqtt (lwmqtt)](https://github.com/256dpi/arduino-mqtt) - the maintained MQTT client, ESP32 example included (Round 3).
- [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle) - ETSI sub-bands, 1 % at 868.0–868.6 MHz (Round 1).
- [MetaGeek - Why channels 1, 6 and 11](https://www.metageek.com/training/resources/why-channels-1-6-11) - 2.4 GHz overlap; page updated 2025-08 (Round 4).
- [Arduino-ESP32 - ESP-NOW class API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/espnow.html) - the newer `ESP32_NOW.h` wrapper; the sketches here use the C API instead (Appendix A).
- The [resource bank](./Z-resources-bank.md) - capture recipes, MQTT cheat sheet.

---

## 📎 Appendix A - Reference sketches

Check the receive-callback signature against your core: **arduino-esp32 3.x** uses `esp_now_recv_info_t *`, **2.x** uses `const uint8_t *mac`. The C functions used below are documented in ESP-IDF (Round 2 source). arduino-esp32 3.x also ships a newer class API (`ESP32_NOW.h`, `ESP_NOW.begin()`); pick one and do not mix the two.

**MAC printer**

```cpp
#include <WiFi.h>
void setup() { Serial.begin(115200); WiFi.mode(WIFI_STA); Serial.println(WiFi.macAddress()); }
void loop() {}
```

**Sender**

```cpp
#include <WiFi.h>
#include <esp_now.h>

uint8_t peerMAC[] = {0x24, 0x6F, 0x28, 0x00, 0x00, 0x00};   // receiver's MAC
typedef struct { char device[16]; float temp; int count; } msg_t;
msg_t data;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) { Serial.println("init failed"); return; }
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, peerMAC, 6);
  peer.channel = 0;                 // current channel
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

void loop() {
  strcpy(data.device, "node-a");
  data.temp = 22.4;
  data.count++;
  esp_now_send(peerMAC, (uint8_t *)&data, sizeof(data));
  Serial.printf("sent #%d\n", data.count);
  delay(1000);
}
```

**Receiver**

```cpp
#include <WiFi.h>
#include <esp_now.h>

typedef struct { char device[16]; float temp; int count; } msg_t;

void on_recv(const esp_now_recv_info_t *info, const uint8_t *buf, int len) {
  msg_t *m = (msg_t *)buf;
  Serial.printf("from %02x:%02x:%02x:%02x:%02x:%02x  %s %.1f #%d\n",
    info->src_addr[0], info->src_addr[1], info->src_addr[2],
    info->src_addr[3], info->src_addr[4], info->src_addr[5],
    m->device, m->temp, m->count);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(on_recv);
}
void loop() {}
```

**Bridge** - same callback, plus MQTT. Keep the Wi-Fi connection: `WiFi.begin(ssid, pass)` before `esp_now_init()`, and note `WiFi.channel()` as the channel the peer must use. The radio callback only copies; `loop()` publishes, so a slow broker never blocks the Wi-Fi task.

```cpp
#include <WiFi.h>
#include <esp_now.h>
#include <MQTT.h>

WiFiClient net;
MQTTClient mqtt;                  // 128 B read + 128 B write by default

typedef struct { char device[16]; float temp; int count; } msg_t;
volatile bool pending = false;
msg_t latest;

void on_recv(const esp_now_recv_info_t *info, const uint8_t *buf, int len) {
  if (len != sizeof(msg_t)) return;
  memcpy(&latest, buf, sizeof(latest));
  pending = true;                 // copy only, no MQTT from here
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin("podNN", "wifipassword");
  while (WiFi.status() != WL_CONNECTED) delay(200);
  Serial.printf("channel %d\n", WiFi.channel());     // the peer must use this one
  mqtt.begin("192.168.14.1", net);
  esp_now_init();
  esp_now_register_recv_cb(on_recv);
}

void loop() {
  if (!mqtt.connected()) mqtt.connect("espnow-bridge");
  mqtt.loop();
  if (pending) {
    pending = false;
    char json[96];
    snprintf(json, sizeof(json), "{\"device\":\"%s\",\"temp\":%.1f}", latest.device, latest.temp);
    mqtt.publish("espnow/sensor", json);
  }
}
```

## 📎 Appendix B - the study

Read this **when a round makes you want it**, not before.

**Bands.** IoT radios live in unlicensed ISM bands. 2.4 GHz is worldwide and fast, but absorbed by water and walls, and shared with Wi-Fi, BLE, Zigbee and microwave ovens. Sub-GHz (868 MHz in the EU) penetrates better and reaches further at lower power, but regulators ration it: 1 % duty cycle on the main LoRaWAN channels means 864 seconds of airtime per day. Range and power are not properties of a chip; they are properties of antenna, wall, duty cycle and neighbouring traffic.

**The physics in one paragraph.** Free-space path loss grows with the square of distance and the square of frequency - every doubling of distance or frequency costs about 6 dB. Walls, glass and people add absorption, and 2.4 GHz water (leaves, bodies, rain) is the worst case. Lower frequency also *bends* better around obstacles, which is why sub-GHz reaches through a polytunnel that 2.4 GHz cannot. Spreading: Wi-Fi uses OFDM, BLE GFSK, LoRa a chirp spread spectrum - three ways to put bits on a carrier. You are not asked to derive them, only to know the name and the consequence (bandwidth vs. range vs. robustness).

**The medium is shared.** Radio has no switch: everyone on the channel contends. 802.11 uses CSMA/CA - listen, wait a random backoff, transmit, wait for an ACK, retransmit if none. Two nodes that cannot hear each other still collide (hidden node). ESP-NOW skips association but not the contention: your frame still waits behind whatever else is in the air, which is exactly what Round 4 measures.

**Why a Wi-Fi join is expensive.** Scan → authenticate → associate → WPA handshake → DHCP → DNS → TCP. Seconds of radio-on time before the first payload, repeated after every roam. ESP-NOW replaces that with one vendor-specific action frame addressed to a MAC.

**What "connectionless" costs.** No association, no ACK you can rely on, no retransmission, no broker keeping last value. Frame loss is normal. Reliability is something you add above the frame - sequence numbers, an ACK topic, or accepting loss.

**Frame size and rate.** Version 1.0 carries at most 250 bytes per frame at a default bit rate of 1 Mbps; version 2.0 (newer chips and IDF releases) raises the payload to 1470 bytes. Either way the frame is small compared with a Wi-Fi frame's 1500-byte payload: the protocol is built for frequent little readings, not bulk transfer. Check which version your board and core give you before you plan a payload.

**Encryption.** ESP-NOW uses CCMP with a PMK/LMK pair; without an LMK for the peer, frames are unencrypted. In this lab: unencrypted, sensor values only.

**The bridge's constraint.** One 2.4 GHz radio. The ESP-NOW peer and the Wi-Fi link must share a channel; a mismatch is `ESP_ERR_ESPNOW_CHAN` on the sender and silence on the receiver.

**Measurement.** "Latency" is physical press to physical reaction, not ping. The method is part of the number: phone slow-motion at 240 fps resolves ~4 ms per frame; a serial timestamp measures the firmware, not the light.

## 📎 Appendix C - sniffer recipe

1. Flash [`sp4rkie/ultra-espnow-sniff`](https://github.com/sp4rkie/ultra-espnow-sniff) to a third ESP32; it puts the radio in promiscuous mode on your channel.
2. Capture during Round 2, open the pcap, find one vendor action frame: source/destination MAC, the vendor header, your payload.
3. A single observer proves presence, never absence - it misses frames depending on where it sits. Say so in your answer.
