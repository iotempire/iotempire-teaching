# Module 5 – Wireless Technologies & ESP-NOW Micro-Networking

[← Back to Module 4](./04-mqtt-and-integration.md) | [Quick module index](./00-index.md) | [Next: Module 6 →](./06-industrial-protocols-and-bridging.md)

**Course placement:** Fri 2026-12-04 - the wireless day. We screen two videos on LoRa, compute one link budget, then build the ESP-NOW chain that makes the answer testable. One task, four moves, **one source each**. Everything to *study* is in the [appendix](#-appendix-b---the-study).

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

**Done when you can show:** one short answer per job, in your own words · a raw ESP-NOW exchange with both MACs · an ESP-NOW → MQTT bridge that publishes to your broker · two measured numbers with the method behind them. ◇ A LoRa range walk, if the boards are out.

**Constraints.** 2 nodes + 1 router per pod. ESP-NOW and Wi-Fi share the radio: same channel, or the bridge hears nothing. Payload ≤ 250 bytes. No association, no DHCP, no TCP on the ESP-NOW path. Coordinate channels with the other pods.

## 🧭 How it runs

One task, in one go: **watch and compute, answer, send and bridge, measure**. The moves are in order; if something breaks, fix that move before moving on - a channel mismatch is the usual cause. `◇ Task 2` is the LoRa walk, only when the boards are out.

## The Build - **Challenging**

### ★ Task 1 - Answer the challenge

**Proves:** Goals 1–4 · **Produces:** one computed link budget, four answers from the screening, four job answers in `## Study log` - a list, not a table - and a working chain that makes two of them measurable.

1. Watch together [#112 LoRa / LoRaWAN De-Mystified](https://www.youtube.com/watch?v=hMOwbNUpDQA) at 1.5x with German subtitles, and take keywords for two questions: *what does LoRa buy with its link budget, and what does it pay for it?* and *what is a link budget - what does it do for LoRa, how do you compute it, and why is LoRa special compared with other radio technologies?*
2. One minute, no video: answer both from your keywords in `## Study log`.
3. Watch together [#172 ESP32/ESP8266 point-to-point (ESP-NOW), compared with LoRa](https://www.youtube.com/watch?v=6NsBN42B80Q) at 1.5x, with two more questions: *which problem does ESP-NOW simply not have, and which one does it hand you instead?* and *the budget is about 155 dB - what does the signal spend it on between the transmitter and the receiver? Name the losses and the gains.*
4. One minute, no video: answer both new questions from your keywords in `## Study log`.

**Compute one link budget.** #112 gave you the terms and #172 the comparison; the tension is the point - LoRa is the exciting answer, ESP-NOW is the easy one, and the greenhouse needs both. Now use the terms on one job:

```text
P_tx      : 14 dBm     the usual ceiling in EU868; check your board and sub-band
G_tx      : 2 dBi      a quarter-wave antenna
G_rx      : 2 dBi
L_cable   : 1 dB       pigtail and connectors, both ends together
S         : -137 dBm   receiver sensitivity, SF12 at 125 kHz
margin    : P_tx + G_tx + G_rx - L_cable - S
```

Free space at 868 MHz costs about 91 dB for the first kilometre and 6 dB more for every doubling. The formula is in [Appendix B](#-appendix-b---the-study), together with what the model leaves out. Subtract the first kilometre from your margin and count the doublings you can still afford.

Write one sentence: if that comes out in the hundreds of kilometres, you have found the model's blind spot, not the range. Which term does free space leave out, and why does your answer list say 2–15 km?

**Source (verified 2026-12-02):** the two videos; the path-loss formula is standard RF arithmetic (worked through in [Appendix B](#-appendix-b---the-study)), and [Appendix D](#-appendix-d---further-watching) has the long version.

**Answer the four jobs as a list.** Two lines that matter: the radio you pick, and the constraint that decided it. The template adds two more for the honest part.

- soil moisture in a tunnel
- the gate at the far end
- the coin-cell button for the night crew
- an indoor temperature node in the packing shed, next to the router

Write it like this in `## Study log`, one block per job:

```text
job       : far gate
radio     : ...
because   : ...            <- the constraint, not the datasheet
confident : yes / no, and what I could not check
```

Use the numbers from the two videos. If you need one more, look it up and say where you got it - the sources under [Resources](#-resources) are the ones we trust.

**Numbers you may argue with** (from the videos and the duty-cycle source): Wi-Fi 30–50 m at 100–300 mA · BLE 10–30 m at 10–20 mA · LoRaWAN at 868 MHz, 2–15 km, 51–222 B per message, seconds of airtime and 1 % duty cycle · ESP-NOW 50–100 m, 250 B per frame, under 2 ms, transmitting for microseconds.

**Source (verified 2026-11-30):** [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle) - the ETSI sub-band limits that make sub-GHz a rationed resource (sub-band M, 868.0–868.6 MHz, is 1 %).

**Send a frame, then bridge it to MQTT.** Two boards, no router in the path yet. First light is the frame; the bridge is the same callback with a broker behind it.

- Print both MACs - snippet in [Appendix A](#-appendix-a---reference-sketches).
- Sender: `esp_now_init` → add the peer → send a struct. Receiver: `esp_now_register_recv_cb` → print the payload.
- Break that link three ways and note the exact error each time: forget `add_peer`, put the two boards on different channels, send 300 bytes. *Optional:* see the frame you just sent in the air - [Appendix C](#-appendix-c---sniffer-recipe).
- Now the bridge: that board joins the pod Wi-Fi, prints its channel, copies each frame into a global, and publishes from `loop()` - the radio callback is not the place to wait for a broker.
- Verify: `mosquitto_sub -h 192.168.14.1 -v -t 'espnow/#'`. Then break it once: change the router's channel and watch both sides.

**Sources (verified 2026-11-30):** [ESP-IDF - ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - the frame format, the peer list, `ESP_ERR_ESPNOW_CHAN` (the error you meet when the channel is wrong), and the rule that the receive callback runs in the Wi-Fi task and must not block. [arduino-mqtt (lwmqtt)](https://github.com/256dpi/arduino-mqtt) - the maintained MQTT client; PubSubClient, still in most tutorials, is unmaintained since 2026 and caps a packet at 256 B, about one ESP-NOW payload including the topic.

**Measure the difference.**

- Button on A drives an LED on B over ESP-NOW. Measure press → light (phone slow-motion, logic analyser, or serial timestamps - **state the method**).
- Same action over Wi-Fi/MQTT: button → broker → bridge/dashboard → LED.
- Repeat with the class traffic on. Two numbers, one sentence on what the Wi-Fi path added.
- What you just measured is **latency** - physical press to physical reaction, not ping. The number is only as good as the method behind it.

**Source (verified 2026-11-30):** [MetaGeek - Why channels 1, 6 and 11](https://www.metageek.com/training/resources/why-channels-1-6-11) - why the channel you share is the variable you are measuring (page updated 2025-08, now under Oscium).

**Log it.** Everything from the four moves in `## Study log`, in your own words: the four answers, the two errors you produced on purpose, and the numbers with their method.

### ◇ Task 2 (Stretcher) - Walk the LoRa boards out of the building

**Proves:** Goal 1, with a measured number instead of a datasheet. **Produces:** a range log with distance, RSSI, SNR and antenna per position.

Your instructor brings 2-4 LoRa evaluation boards. Do the boring part first: one board sends a counter, the other receives it, three metres apart, indoors. When that works, take them outside and walk until the packets stop.

Log per position: distance, RSSI, SNR, antenna in use. Then answer in one sentence each: where did it stop, and what was in the way?

Keep the send rate low. The band is rationed to 1 % airtime, so a tight send loop is a duty-cycle violation, not a range test. Any point-to-point example works ([sandeepmistry/arduino-LoRa](https://github.com/sandeepmistry/arduino-LoRa), or RadioHead `RH_RF95`); keep it to a counter plus RSSI.

**Source (verified 2026-11-30):** [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle), the same 1 % you quoted in the answer list. It applies to you now.

## Ask an LLM - then verify

Treat every answer as a claim to test against your radios.

- "Why does LoRa reach ten kilometres on 20 dBm while Wi-Fi reaches fifty metres on the same power? Give the two terms that carry the difference."
- "Compare ESP-NOW, BLE and LoRaWAN for a coin-cell button that must work for a year. Which numbers change if it reports every 15 minutes?"
- "What exactly does a Wi-Fi station do between power-on and its first sensor byte - and which of those steps does ESP-NOW skip?"
- "My ESP-NOW bridge publishes nothing although the receiver prints frames. What are the three most likely causes?"

Wrong, vague or over-confident answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Collect the odd bits in `## Study log` and say them out loud - a frame that arrived twice, a channel that moved by itself, a latency number that was a timer artefact.

## ✅ Evidence

1. The four answers from the screening and your computed link budget, with the term free space leaves out named.
2. The four answers from the answer move, in your own words, with the unverified number marked.
3. Both MACs and the serial output from the frame move.
4. The bridge flow and the MQTT message.
5. Two latency numbers, the method, and one sentence on the difference.
6. *Optional:* the pcap (Appendix C) or the LoRa walk log (Task 2).

## 📚 Resources

One verified primary source per move, checked 2026-11-30 unless dated otherwise. If a link rots, say so in `## Study log` - that is a finding, not an excuse.

**Start here - two videos** (screened in class at 1.5x with German auto-subtitles; questions in the first move).

- [#112 LoRa / LoRaWAN De-Mystified](https://www.youtube.com/watch?v=hMOwbNUpDQA) - 2017, link budget and why sub-GHz is rationed.
- [#172 ESP32/ESP8266 point-to-point (ESP-NOW), compared with LoRa](https://www.youtube.com/watch?v=6NsBN42B80Q) - 2017, the honest comparison.

Then, one per move:

- [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle) - ETSI sub-bands, 1 % at 868.0–868.6 MHz (the answer list, and Task 2).
- [ESP-IDF - ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - frames, peers, channel rules, v1.0/v2.0 sizes, callback rules (frame and bridge).
- [arduino-mqtt (lwmqtt)](https://github.com/256dpi/arduino-mqtt) - the maintained MQTT client, ESP32 example included (bridge).
- [MetaGeek - Why channels 1, 6 and 11](https://www.metageek.com/training/resources/why-channels-1-6-11) - 2.4 GHz overlap; page updated 2025-08 (measure).
- [sandeepmistry/arduino-LoRa](https://github.com/sandeepmistry/arduino-LoRa) - the smallest point-to-point LoRa sketch (Task 2).
- [Arduino-ESP32 - ESP-NOW class API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/espnow.html) - the newer `ESP32_NOW.h` wrapper; the sketches here use the C API instead (Appendix A).
- [Getting Started with ESP-NOW (Random Nerd Tutorials)](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) - written tutorial with a video; the sender/receiver pair is the same shape as Appendix A. *While reading:* which steps does ESP-NOW skip, and why must both boards sit on the same channel?
- [Appendix D](#-appendix-d---further-watching) - five more videos on LoRa, antennas and range, for after the session.
- The [resource bank](./Z-resources-bank.md) - capture recipes, MQTT cheat sheet.

---

## 📎 Appendix A - Reference sketches

Check the receive-callback signature against your core: **arduino-esp32 3.x** uses `esp_now_recv_info_t *`, **2.x** uses `const uint8_t *mac`. The C functions used below are documented in ESP-IDF (the ESP-NOW source). arduino-esp32 3.x also ships a newer class API (`ESP32_NOW.h`, `ESP_NOW.begin()`); pick one and do not mix the two.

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

Read this **when a move makes you want it**, not before.

**Bands.** IoT radios live in unlicensed ISM bands. 2.4 GHz is worldwide and fast, but absorbed by water and walls, and shared with Wi-Fi, BLE, Zigbee and microwave ovens. Sub-GHz (868 MHz in the EU) penetrates better and reaches further at lower power, but regulators ration it: 1 % duty cycle on the main LoRaWAN channels means 864 seconds of airtime per day. Range and power are not properties of a chip; they are properties of antenna, wall, duty cycle and neighbouring traffic.

**The physics in one paragraph.** Free-space path loss grows with the square of distance and the square of frequency - every doubling of distance or frequency costs about 6 dB. Walls, glass and people add absorption, and 2.4 GHz water (leaves, bodies, rain) is the worst case. Lower frequency also *bends* better around obstacles, which is why sub-GHz reaches through a polytunnel that 2.4 GHz cannot. Spreading: Wi-Fi uses OFDM, BLE GFSK, LoRa a chirp spread spectrum - three ways to put bits on a carrier. You are not asked to derive them, only to know the name and the consequence (bandwidth vs. range vs. robustness).

**Link budget by hand.** Received power = transmit power + both antenna gains - cable losses - path loss. Subtract the receiver sensitivity (mind the sign) and you have the margin. Free-space path loss at 868 MHz is `32.44 + 20·log10(868) + 20·log10(d_km)` dB: 91 dB at 1 km, 6 dB more per doubling. Note the name - *free space*. Everything the model leaves out is what makes the real answer smaller.

**The medium is shared.** Radio has no switch: everyone on the channel contends. 802.11 uses CSMA/CA - listen, wait a random backoff, transmit, wait for an ACK, retransmit if none. Two nodes that cannot hear each other still collide (hidden node). ESP-NOW skips association but not the contention: your frame still waits behind whatever else is in the air, which is exactly what the measurement move measures.

**Why a Wi-Fi join is expensive.** Scan → authenticate → associate → WPA handshake → DHCP → DNS → TCP. Seconds of radio-on time before the first payload, repeated after every roam. ESP-NOW replaces that with one vendor-specific action frame addressed to a MAC.

**What "connectionless" costs.** No association, no ACK you can rely on, no retransmission, no broker keeping last value. Frame loss is normal. Reliability is something you add above the frame - sequence numbers, an ACK topic, or accepting loss.

**Frame size and rate.** Version 1.0 carries at most 250 bytes per frame at a default bit rate of 1 Mbps; version 2.0 (newer chips and IDF releases) raises the payload to 1470 bytes. Either way the frame is small compared with a Wi-Fi frame's 1500-byte payload: the protocol is built for frequent little readings, not bulk transfer. Check which version your board and core give you before you plan a payload.

**Encryption.** ESP-NOW uses CCMP with a PMK/LMK pair; without an LMK for the peer, frames are unencrypted. In this lab: unencrypted, sensor values only.

**The bridge's constraint.** One 2.4 GHz radio. The ESP-NOW peer and the Wi-Fi link must share a channel; a mismatch is `ESP_ERR_ESPNOW_CHAN` on the sender and silence on the receiver.

**Measurement.** "Latency" is physical press to physical reaction, not ping. The method is part of the number: phone slow-motion at 240 fps resolves ~4 ms per frame; a serial timestamp measures the firmware, not the light.

## 📎 Appendix C - sniffer recipe

1. Flash [`sp4rkie/ultra-espnow-sniff`](https://github.com/sp4rkie/ultra-espnow-sniff) to a third ESP32; it puts the radio in promiscuous mode on your channel.
2. Capture while you send frames, open the pcap, find one vendor action frame: source/destination MAC, the vendor header, your payload.
3. A single observer proves presence, never absence - it misses frames depending on where it sits. Say so in your answer.

## 📎 Appendix D - further watching

Not required. These are for the evening when LoRa or the antennas got interesting, or for the stretcher walk in Task 2. All from Andreas Spiess, all still online (checked 2026-12-02).

- [#296 LoRa propagation, range, antennas and link budget](https://www.youtube.com/watch?v=BOc3N3Yl38o) - a recorded stage talk; the slow version of the arithmetic from #112, with propagation and antennas on top.
- [#182 ESP32 LoRa boards: what you need to know before you buy](https://www.youtube.com/watch?v=CJNq2I_PDHQ) (2018) - the ESP32, the transceiver, the antenna and the power management, judged as a buyer.
- [#188 Antenna tutorial incl. a cheap DIY antenna tester](https://www.youtube.com/watch?v=J3PBL9oLPX8) (2018) - what antennas actually do, and how to measure one without a lab.
- [#120 LoRa/LoRaWAN range world record attempt](https://www.youtube.com/watch?v=adhWIo-7gr4) (2017) - how far it really goes when someone takes it seriously.
- [#257 Sigfox vs. LoRaWAN](https://www.youtube.com/watch?v=_Pj0nGPgN3s) (2019) - the other LPWAN, and why link budget and message size move together.

*Two questions to carry into the stretcher walk:* (1) In #182, which three parts of a board decide what its radio can do? (2) In #120, the expensive antennas did not win by the margin you would expect - what does that say about the link budget from #112?
