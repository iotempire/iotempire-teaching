# Module 5 – Wireless Technologies & ESP-NOW Micro-Networking

[← Back to Module 4](./04-mqtt-and-integration.md) | [Quick module index](./00-index.md) | [Next: Module 6 →](./06-industrial-protocols-and-bridging.md)

**Course placement:** Fri 2026-12-04 - the wireless day. The toolchain goes on first (one laptop per pod), then the LoRa lecture and one computed link budget, then three prepared sketches that turn the theory into a working ESP-NOW bridge. Everything to *study* is in the [appendix](#-appendix-b---the-study).

## ⚙️ Start here - one laptop per pod

Before the lecture, and while it runs: one laptop per pod installs the toolchain. The download is the long pole of the day, so start it now.

Install the CLI once per laptop - skip it if `pio --version` already works:

```sh
uv tool install --with pip platformio
uv tool update-shell          # then restart the shell
pio --version                 # an existing pio on PATH is also fine
cd module5-lab/screen-mqtt
pio run                       # compile only - pulls the ESP32-S3 toolchain
```

No `uv`? [Install it first](./Z-resources-bank.md#python-environment-with-uv-optional). No serial port? The [PlatformIO section](./Z-resources-bank.md#platformio-cli-and-the-sticks3) has udev, `dialout` and the download-mode trick; the [lab's flash card](./module5-lab/README.md) has the troubleshooting table.

## 🧑‍🏫 Ask the prof

This class is an experiment, and it says so. The curriculum is being modernized while AI changes education faster than any syllabus can follow, and companies increasingly expect graduates to "do AI first" - or only. We deliberately go the other way: first understand the system and the packet, then use AI as a tool whose answers you verify. That is why some days are rougher than a polished course, and why a thing that breaks and can be explained is worth more here than a script that runs.

Bring your questions, especially the constructive ones. Some will be answered at the blackboard in the spirit of Feynman's open lectures - drawing, admitting what I do not know, and looking it up in front of you. The point is not that the instructor has memorized the stack; it is that a human is in the room with you, and that building a learning environment is a fickle thing that takes a lot of experimentation. Write what stays open in `## Study log`; unanswered questions are the real syllabus.

And remember what the goals are: you have to prove the **learning goals**, not finish the tasks. If a task feels convoluted, negotiate a different one; unfinished exploration with your logs and doubts counts as evidence. The full rule is in [How tasks and evidence work](./00-index.md#how-tasks-and-evidence-work).

## 🎯 Learning Goals

1. Place the bands and their costs: 2.4 GHz vs sub-GHz, range, duty cycle, interference.
2. Choose a radio per greenhouse job and defend each choice in one sentence.
3. Send ESP-NOW frames and name what the stack skipped.
4. Bridge ESP-NOW into MQTT and measure the difference against Wi-Fi/MQTT.

## 📖 The Challenge - The Greenhouse With Too Many Radios

**Klimapark GmbH** runs polytunnels. Agronomist **Dr. Elif Kaya** wants soil moisture and temperature in three tunnels, a gate controller at the far end, and a battery button for the night crew. The first proposal uses Wi-Fi for everything: the far nodes drop out, the button eats a coin cell in a week, the gate reacts in seconds.

Operations manager **Tobias Kern** asks the question the module is built on: *"Which radio fits each job - and what does it cost in range, latency, power and payload?"*

**Done when you can show:** one short answer per job, in your own words · one board turning a color from `mosquitto_pub` and a button press in the broker · a raw ESP-NOW exchange with both MACs · an ESP-NOW → MQTT bridge that publishes to your broker · two measured numbers with the method behind them. ◇ A LoRa range walk, or a temperature on the Grove port.

**Constraints.** 2 StickS3 boards + 1 router per pod, and one laptop per pod for the toolchain. ESP-NOW and Wi-Fi share the radio: same channel, or the bridge hears nothing. Payload ≤ 250 bytes. No association, no DHCP, no TCP on the ESP-NOW path. Coordinate channels with the other pods. The boards have no user LED - the screen is the output.

## 🧭 How it runs

Theory first, then hardware: **watch and compute, answer** (Task 1), then **flash, pair, bridge, measure** (Tasks 2-4). Task 1 needs no board. Tasks 2-4 use the prepared sketches in [the lab](./module5-lab/), and you change three values in `secrets.h`, not the program.

## The Build - **Challenging**

### ★ Task 1 - Answer the challenge

**Proves:** Goals 1–2 · **Produces:** two things in `## Study log`: one computed link budget, then the four job answers.

1. Watch together [#112 LoRa / LoRaWAN De-Mystified](https://www.youtube.com/watch?v=hMOwbNUpDQA) at 1.5x with German subtitles, and take keywords for two questions: 
    - *What does LoRa buy with its link budget, and what does it pay for it?*
    - *What is a link budget - what does it do for LoRa, how do you compute it, and why is LoRa special compared with other radio technologies?*
2. One minute, no video: answer both from your keywords in `## Study log`.
3. Watch together [#172 ESP32/ESP8266 point-to-point (ESP-NOW), compared with LoRa](https://www.youtube.com/watch?v=6NsBN42B80Q) at 1.5x, with two more questions: 
    - *Which problem does ESP-NOW simply not have, and which one does it hand you instead?*
    - *The budget is about 155 dB - what does the signal spend it on between the transmitter and the receiver? Name the losses and the gains.*
4. One minute, no video: answer both new questions from your keywords in `## Study log`.

**Compute one link budget.** #112 gave you the terms and #172 the comparison: LoRa is the exciting answer, ESP-NOW is the easy one, and the greenhouse needs both. Now use the terms on one job:

```text
P_tx      : 14 dBm     the usual ceiling in EU868; check your board and sub-band
G_tx      : 2 dBi      a quarter-wave antenna
G_rx      : 2 dBi
L_cable   : 1 dB       pigtail and connectors, both ends together
S         : -137 dBm   receiver sensitivity, SF12 at 125 kHz
margin    : P_tx + G_tx + G_rx - L_cable - S
```

If you feel a formula is missing here, your feeling is right - it is not far. [Venture below](#-appendix-b---the-study).

Free space at 868 MHz costs about 91 dB for the first kilometer and 6 dB more for every doubling. Subtract the first kilometer from your margin and count the doublings you can still afford.

Write one sentence: if that comes out in the hundreds of kilometers, you have found the model's blind spot, not the range. Which term does free space leave out, and why is the honest answer 2–15 km instead of hundreds?

**Source (verified 2026-12-02):** the two videos; the path-loss formula is standard RF arithmetic (worked through in [Appendix B](#-appendix-b---the-study)), and [Appendix D](#-appendix-d---further-watching) has the long version.

**Write the four job answers.** Two lines that matter: the radio you pick, and the constraint that decided it.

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

**Log it.** The four screening answers, the computed budget and the four job answers, in `## Study log`, in your own words.

**⬇︎ ===== DRAFT BOUNDARY - content below is a provisional draft ===== ⬇︎**

> **Actually, highly experimental.** Even more than usual. The hands-on half is a first run: bugs and errors are expected and they are part of the fun. When something breaks, read the error, try the prompts under [Ask an LLM](#ask-an-llm---then-verify), and log it. (Some M5StickC Plus are available for fallback).

### ★ Task 2 - First contact: the screen obeys MQTT

**Proves:** Goals 2 and 4, first half · **Produces:** a board that turns green from `mosquitto_pub`, and a button press in the broker.

You can try this on your own, based on the example source linked below. However, the sketch is already written. It subscribes to `<NODE_NAME>/led/set` and fills the screen with the color named in the message; button A is published to `<NODE_NAME>/button` and you find it in `module5-lab/screen-mqtt/`. Again, feel free to design it yourself, prompt it yourself, or make your own directory somewhere and copy its content from screen-mqtt.

1. In `module5-lab/screen-mqtt/` (next to this module in the workbook - the [lab card](./module5-lab/README.md) has the full setup), copy `include/secrets.h.example` to `include/secrets.h` and replace the example values: `pod14` with your pod, `wifipassword` with the one on your router, `192.168.14.1` with its address, and `stick-a` with your node name. If you just copy the code, take a look at it and try to understand - explain it to each other in the pod.
2. `pio run -t upload`, from that folder. If the upload cannot find the board, hold the side reset about 2 s until the green status LED blinks, then retry. Still running M5's factory demo? `pio run -t erase` first. The S3 stays in download mode after an upload (green LED blinking, no serial), and `esptool.py run` does not start it on this board (tested 2026-12-03). Power-cycle: **double-tap the power button** to switch off, then a short press (or replug the USB cable) to switch on. Then `pio device monitor` (115200, Ctrl+C quits): you should see `[boot]`, `[wifi] ok ...`, `[mqtt] ...` and an `[alive]` line every 5 s. `wifi FAILED` on the screen means the SSID or password is wrong, or the AP is 5 GHz.
3. From the laptop: `mosquitto_pub -h 192.168.14.1 -t stick-a/led/set -m green`. The message arrives and the sketch fills the screen green. Try `blue`, `white`, `off`.
4. Press button A and watch `mosquitto_sub -h 192.168.14.1 -v -t 'stick-a/#'`.
5. Break it once: wrong topic, wrong broker IP, or wrong password - note what the board and the laptop each show.

**Source (verified 2026-12-02):** [M5StickS3 documentation](https://docs.m5stack.com/en/core/StickS3) - the board, the pin map and the `platformio.ini`; [arduino-mqtt](https://github.com/256dpi/arduino-mqtt) - the client inside the sketch.

**Log it.** The command that turned the screen green, the button message, and the error you produced.

<a id="task-2-prompt"></a>

<details>
<summary>Task 2 prompt - if you like to use an agent to build the screen sketch from scratch</summary>

```text
Set up a PlatformIO Arduino project in this empty folder for an M5StickS3 (ESP32-S3). Use platform = espressif32@6.12.0, board = esp32-s3-devkitc-1, framework = arduino, board_build.partitions = default_8MB.csv, board_build.arduino.memory_type = qio_opi, and the build flags -DESP32S3 -DBOARD_HAS_PSRAM -mfix-esp32-psram-cache-issue -DARDUINO_USB_CDC_ON_BOOT=1 -DARDUINO_USB_MODE=1. Add lib_deps = m5stack/M5Unified, m5stack/M5PM1, 256dpi/MQTT and monitor_speed = 115200. Read Wi-Fi SSID, password, broker host, port and node name from include/secrets.h; also create include/secrets.h.example and a .gitignore for .pio/ and secrets.h.

In src/main.cpp, use M5Unified: connect to Wi-Fi, show the IP on screen, connect to the broker, subscribe to <node>/led/set, and fill the screen with the color in the payload (red, green, blue, yellow, white; "off" is black). Publish <node>/button = "pressed" when button A is pressed, and show the connection state and the last command on screen. Reconnect if Wi-Fi or MQTT drops.

Verify with pio run. Then tell me how to upload (pio run -t upload), how to enter download mode on the M5StickS3 if no port appears, and how to erase old firmware.
```

</details>

<a id="recovery-prompt"></a>

<details>
<summary>If the prepared sketch fails - recovery prompt</summary>

```text
This is my PlatformIO project for an M5StickS3: platformio.ini, src/main.cpp and include/secrets.h.example are below, and this is the exact error: [paste]. Find the cause and give me the corrected files in full, plus a list of what you changed. Do not simplify the behavior; keep Wi-Fi, MQTT, ESP-NOW and the pins as they are. If the error is about the port or the upload, give me the download-mode steps for the M5StickS3 and the pio run -t erase command.

[platformio.ini]
[src/main.cpp]
[include/secrets.h.example]
```

</details>

### ★ Task 3 - Two boards, one frame

**Proves:** Goal 3 · **Produces:** both MACs, a counter arriving on the second screen, and three errors you produced on purpose.

Both boards join the pod Wi-Fi on purpose: ESP-NOW and Wi-Fi share one radio, so the same AP is what puts them on the same channel.

1. Flash `espnow-receiver` first. Its MAC and channel are on the screen and in the serial monitor.
2. Put that MAC into `PEER_MAC` in `espnow-sender/include/secrets.h`, flash the sender, and check that both print the same channel.
3. Press A: the receiver turns green and the counter runs.
4. Break it three ways and note the exact error: a wrong `PEER_MAC`, the two boards on different channels, and a payload larger than 250 bytes.

**Source (verified 2026-11-30):** [ESP-IDF - ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - the frame format, the peer list, `ESP_ERR_ESPNOW_CHAN` (the error you meet when the channel is wrong), and the rule that the receive callback runs in the Wi-Fi task and must not block.

*Optional:* see the frame you just sent in the air - [Appendix C](#-appendix-c---sniffer-recipe).

**Log it.** Both MACs, the serial output of both boards, and the three errors.

<a id="task-3-prompt"></a>

<details>
<summary>Task 3 prompt - if you like to use an agent to build the pair from scratch</summary>

```text
Add two PlatformIO Arduino projects for the M5StickS3 in this folder: espnow-sender and espnow-receiver. Use the same board configuration as the screen sketch (platform = espressif32@6.12.0, board = esp32-s3-devkitc-1, board_build.partitions = default_8MB.csv, board_build.arduino.memory_type = qio_opi, USB CDC on boot, m5stack/M5Unified and m5stack/M5PM1). Keep Wi-Fi, broker and node name in include/secrets.h, and add PEER_MAC to the sender.

Both boards join the same Wi-Fi access point, because ESP-NOW and Wi-Fi share one radio and the AP fixes the channel.

Sender: every second send a struct { uint32_t seq; uint8_t pressed; float celsius; } with esp_now_send to PEER_MAC; add the peer with esp_now_add_peer and peer.channel = 0; button A sends immediately.
Receiver: register the receive callback with the arduino-esp32 2.x signature void onRecv(const uint8_t *mac, const uint8_t *data, int len), print its own MAC at boot, and show the counter and the pressed flag on screen.

Verify both with pio run. Tell me how to flash them, and what to check if the receiver shows nothing: same channel, correct PEER_MAC, and the download-mode steps.
```

</details>

If it fails, the [recovery prompt](#recovery-prompt) applies the same way.

### ★ Task 4 - Bridge and measure

**Proves:** Goal 4 · **Produces:** the frame as MQTT and two latency numbers.

1. In `espnow-receiver/src/main.cpp` set `#define BRIDGE 1`, add the broker to its `secrets.h`, flash again. `mosquitto_sub -h 192.168.14.1 -v -t '#'` now shows `<node>/espnow` while the sender still sends.
2. The same button press also goes through the broker: the sender publishes `espnow/button` and the receiver subscribes to it. Green on the screen is ESP-NOW, blue is MQTT.
3. Film the press at 240 fps (or use serial timestamps - **state the method**). Count the frames from the button to green, and from green to blue.
4. Two numbers and one sentence: what the broker path adds, and what that would cost in a control loop.

**Source (verified 2026-11-30):** [MetaGeek - Why channels 1, 6 and 11](https://www.metageek.com/training/resources/why-channels-1-6-11) - why the channel you share is the variable behind the ESP-NOW half of the measurement (page updated 2025-08, now under Oscium).

**Log it.** The bridge message, the two numbers, and the method behind them.

<a id="task-4-prompt"></a>

<details>
<summary>Task 4 prompt - add the bridge from scratch</summary>

```text
Start from the working espnow-receiver project in this folder and add MQTT to it. Connect to the broker from include/secrets.h, publish every received ESP-NOW frame as JSON to <node>/espnow, and subscribe to espnow/button. When a frame arrives over ESP-NOW the screen turns green; when a message arrives on espnow/button it turns blue. Keep network calls out of the radio callback: copy the frame into a global and publish from loop(). Reconnect if the broker drops.

Verify with pio run, then give me the two mosquitto_sub commands to watch both paths.
```

</details>

If it fails, the [recovery prompt](#recovery-prompt) applies the same way.

### ◇ Task 5 (Stretcher) - Walk the LoRa boards out of the building

**Proves:** Goal 1, with a measured number instead of a datasheet. **Produces:** a range log with distance, RSSI, SNR and antenna per position.

Your instructor brings 2-4 LoRa evaluation boards. Do the boring part first: one board sends a counter, the other receives it, three meters apart, indoors. When that works, take them outside and walk until the packets stop.

Log per position: distance, RSSI, SNR, antenna in use. Then answer in one sentence each: where did it stop, and what was in the way?

Keep the send rate low. The band is rationed to 1 % airtime, so a tight send loop is a duty-cycle violation, not a range test. Any point-to-point example works ([sandeepmistry/arduino-LoRa](https://github.com/sandeepmistry/arduino-LoRa), or RadioHead `RH_RF95`); keep it to a counter plus RSSI.

**Source (verified 2026-11-30):** [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle), the same 1 % you quoted in the four job answers. It applies to you now.

### ◇ Task 6 (Stretcher) - A real sensor on the Grove port

**Produces:** a temperature on the screen and in MQTT.

Your instructor solders DS18B20 probes to Grove protoboards with a 4.7 kOhm pull-up, data on the yellow line. Power the probe from 3.3 V - ask before using a board labeled 5 V, because a data line pulled to 5 V can damage the S3.

1. Flash `ds18b20/`, set `secrets.h`, and watch the value on the screen.
2. `mosquitto_sub -h 192.168.14.1 -t 'stick-temp/temp'` on the laptop.
3. Hold the probe in your hand: how many samples until the reading moves? That is the thermal time constant of the probe, not the speed of the sensor.
4. Optional: put the temperature into the ESP-NOW payload so the receiver shows a real value.

**Source (verified 2026-12-02):** [DS18B20 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS18B20.pdf) - 9 to 12 bit resolution, the 4.7 kOhm bus pull-up, and the conversion time that sets your sampling interval.

**Log it.** The reading, the time to react to your hand, and the interval you chose.

<a id="task-6-prompt"></a>

<details>
<summary>Task 6 prompt - if you like to use an agent to build the temperature sketch from scratch</summary>

```text
Create a PlatformIO Arduino project in this folder for the M5StickS3 that reads a DS18B20 on GPIO9 (the Grove yellow line) with paulstoffregen/OneWire and milesburton/DallasTemperature. Use the same board configuration as the other projects in this lab (espressif32@6.12.0, esp32-s3-devkitc-1, 8 MB partitions, qio_opi, USB CDC, m5stack/M5Unified, m5stack/M5PM1, 256dpi/MQTT).

Read the sensor every 2 seconds, show the temperature and the MQTT state on screen, and publish the value as a plain number with two decimals to <node>/temp. Read Wi-Fi, broker and node name from include/secrets.h. Handle a missing sensor (reading -127) without crashing.

Verify with pio run, and give me the wiring check: data, GND, 3.3 V, and the 4.7 kOhm pull-up.
```

</details>

If it fails, the [recovery prompt](#recovery-prompt) applies the same way.

## Ask an LLM - then verify

Treat every answer as a claim to test against your radios.

- "Why does LoRa reach ten kilometers on 20 dBm while Wi-Fi reaches fifty meters on the same power? Give the two terms that carry the difference."
- "Compare ESP-NOW, BLE and LoRaWAN for a coin-cell button that must work for a year. Which numbers change if it reports every 15 minutes?"
- "What exactly does a Wi-Fi station do between power-on and its first sensor byte - and which of those steps does ESP-NOW skip?"
- "My ESP-NOW bridge publishes nothing although the receiver prints frames. What are the three most likely causes?"

When the prepared path does not work, this is the fallback - and paste the file, not a description:

- "Here is my `platformio.ini` and the exact error `Failed to connect to ESP32-S3: No serial data received`. The board is an M5StickS3. Give me the three most likely causes and one command to check each."
- "Here is a working sketch that turns the screen green when it receives `green` on `stick-a/led/set` [paste `module5-lab/screen-mqtt/src/main.cpp`]. Change it so a number from 0 to 255 on the same topic sets the backlight instead. Keep Wi-Fi, MQTT and the button part unchanged, and list the lines you changed."
- "The upload succeeds, the serial monitor is empty and the screen stays black. Here is the `platformio.ini` and the sketch [paste both]. What are the three most likely causes?"

A working sketch plus one change is the shape that works. If the agent rewrites the whole file, ask it for a diff and check that the Wi-Fi and MQTT blocks are untouched.

Wrong, vague or over-confident answers go into `## Study log`.

## 🔁 Curiosities

Collect the odd bits in `## Study log` and say them out loud - a frame that arrived twice, a channel that moved by itself, a latency number that was a timer artefact.

## ✅ Evidence

1. The four answers from the screening and your computed link budget, with the term free space leaves out named.
2. The four job answers, in your own words, with the unverified number marked.
3. The command that turned the screen green and the button message in the broker (Task 2).
4. Both MACs and the serial output of both boards (Task 3).
5. The bridge message, the two latency numbers and the method (Task 4).
6. *Optional:* the pcap (Appendix C), the LoRa walk log (Task 5), or the temperature trace (Task 6).

## 📚 Resources

One verified primary source per task, checked 2026-11-30 unless dated otherwise. If a link rots, say so in `## Study log` - that is a finding, not an excuse.

**Start here - two videos** (screened in class at 1.5x with German auto-subtitles; questions in Task 1).

- [#112 LoRa / LoRaWAN De-Mystified](https://www.youtube.com/watch?v=hMOwbNUpDQA) - 2017, link budget and why sub-GHz is rationed.
- [#172 ESP32/ESP8266 point-to-point (ESP-NOW), compared with LoRa](https://www.youtube.com/watch?v=6NsBN42B80Q) - 2017, the honest comparison.

Then, one per task:

- [The Things Network - Duty Cycle](https://www.thethingsnetwork.org/docs/lorawan/duty-cycle) - ETSI sub-bands, 1 % at 868.0–868.6 MHz (the four answers, and Task 5).
- [ESP-IDF - ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - frames, peers, channel rules, v1.0/v2.0 sizes, callback rules (Tasks 3-4).
- [arduino-mqtt (lwmqtt)](https://github.com/256dpi/arduino-mqtt) - the maintained MQTT client, ESP32 example included (Tasks 2 and 4).
- [MetaGeek - Why channels 1, 6 and 11](https://www.metageek.com/training/resources/why-channels-1-6-11) - 2.4 GHz overlap; page updated 2025-08 (Task 4).
- [The lab](./module5-lab/) - the four runnable projects and the flash card: udev, download mode, troubleshooting (Tasks 2-4 and 6).
- [M5StickS3 documentation](https://docs.m5stack.com/en/core/StickS3) - the board, the pin map and the official `platformio.ini` (Tasks 2-4).
- [M5Unified](https://github.com/m5stack/M5Unified) - the library that drives the screen, the power chip and the buttons on every board here.
- [DS18B20 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS18B20.pdf) - resolution, conversion time, the 4.7 kOhm pull-up (Task 6).
- [sandeepmistry/arduino-LoRa](https://github.com/sandeepmistry/arduino-LoRa) - the smallest point-to-point LoRa sketch (Task 5).
- [Arduino-ESP32 - ESP-NOW class API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/espnow.html) - the newer `ESP32_NOW.h` wrapper; the sketches here use the C API instead (Appendix A).
- [Getting Started with ESP-NOW (Random Nerd Tutorials)](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) - written tutorial with a video; the sender/receiver pair is the same shape as Appendix A. *While reading:* which steps does ESP-NOW skip, and why must both boards sit on the same channel?
- [Appendix D](#-appendix-d---further-watching) - five more videos on LoRa, antennas and range, for after the session.
- The [resource bank](./Z-resources-bank.md) - capture recipes, MQTT cheat sheet.

**Backup board.** An M5StickC Plus/Plus2 (ESP32, not S3) uses `board = m5stick-c` and has a real red LED on **GPIO10, active low**. The sketches here are written for the S3; ask before switching.

---

## 📎 Appendix A - Reference sketches

**The runnable versions are in [the lab](./module5-lab/)** - the same programs, with the MQTT client in the sender and the bridge behind a flag. What follows is the reading copy: the smallest shape of each piece, for when you want to see what the code on your board does.

One trap before you read: the receive-callback signature depends on the core. The lab pins **arduino-esp32 2.x** (`espressif32@6.12.0`), so it uses `const uint8_t *mac`; **3.x** uses `esp_now_recv_info_t *`. The C functions are documented in ESP-IDF (the ESP-NOW source). arduino-esp32 3.x also ships a class API (`ESP32_NOW.h`, `ESP_NOW.begin()`); pick one and do not mix the two.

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

**Bands.** IoT radios live in unlicensed ISM bands. 2.4 GHz is worldwide and fast, but absorbed by water and walls, and shared with Wi-Fi, BLE, Zigbee and microwave ovens. Sub-GHz (868 MHz in the EU) penetrates better and reaches further at lower power, but regulators ration it: 1 % duty cycle on the main LoRaWAN channels means 864 seconds of airtime per day. Range and power are not properties of a chip; they are properties of antenna, wall, duty cycle and neighboring traffic.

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

Not required. These are for the evening when LoRa or the antennas got interesting, or for the stretcher walk in Task 5. All from Andreas Spiess, all still online (checked 2026-12-02).

- [#296 LoRa propagation, range, antennas and link budget](https://www.youtube.com/watch?v=BOc3N3Yl38o) - a recorded stage talk; the slow version of the arithmetic from #112, with propagation and antennas on top.
- [#182 ESP32 LoRa boards: what you need to know before you buy](https://www.youtube.com/watch?v=CJNq2I_PDHQ) (2018) - the ESP32, the transceiver, the antenna and the power management, judged as a buyer.
- [#188 Antenna tutorial incl. a cheap DIY antenna tester](https://www.youtube.com/watch?v=J3PBL9oLPX8) (2018) - what antennas actually do, and how to measure one without a lab.
- [#120 LoRa/LoRaWAN range world record attempt](https://www.youtube.com/watch?v=adhWIo-7gr4) (2017) - how far it really goes when someone takes it seriously.
- [#257 Sigfox vs. LoRaWAN](https://www.youtube.com/watch?v=_Pj0nGPgN3s) (2019) - the other LPWAN, and why link budget and message size move together.

*Two questions to carry into the stretcher walk:* (1) In #182, which three parts of a board decide what its radio can do? (2) In #120, the expensive antennas did not win by the margin you would expect - what does that say about the link budget from #112?
