# Module 7 – Fleet Management & Device Practice

[← Back to Module 6](./06-industrial-protocols-and-bridging.md) | [Quick module index](./00-index.md) | [Next: Module 8 →](./08-final-project-studio.md)

**Course placement:** Mon 2026-12-14, the 08:30–11:30 P slot. The pod watches a fleet update happen, compares the tools that do it, builds one sensor node with AI, and takes that node through one over-the-air change. The project host is your own laptop or the pod's Node-RED container; the point is to feel what a laptop does not provide. Checkpoint 2 follows at the start of the first BS slot, then the project kickoff in the BS slots; the build starts as soon as the kickoff finishes, or on Dec 15.

## 🎯 Learning Goals

1. Inventory a pod's system: what runs where, and what is desired versus observed.
2. Explain what a fleet tool buys - identity, declarative configuration, OTA, rollback, drift - using one demonstrated framework and one alternative.
3. Build one sensor node with AI assistance, connect it, publish it to MQTT, and show it in Node-RED or Home Assistant.
4. Take one change through the air with a documented tool and prove it with the first message after the reboot.
5. Place the ecosystem - firmware frameworks, hubs, and code - and choose one for a home or a project.

## 📖 The Challenge - Thirty Nodes and One Ladder

**Stadtwerke Gütersloh** has a successful pilot: one M5Stack node in one substation, publishing temperature and pressure to a local broker. Network operations lead **Petra Sommer** now wants thirty nodes across the city. The pilot firmware has the Wi-Fi password, the broker IP and the topic string hard-coded; every change means a ladder, a USB cable and a technician in a basement.

Field engineer **Malik Yilmaz** found the first crack: the inventory has thirty rows, but only twenty-eight names answer on the broker. Two nodes were cloned from the same image and publish under the same name; one still reports the old threshold. Petra's question is operational: *"How do I change a threshold on thirty devices without visiting thirty basements - and how do I know which one did not get it?"*

**The same problem at home.** A home lab has the same shape at a smaller scale: a few sensors, a broker, a dashboard, and a service that should come back after a reboot. If you run Home Assistant, you already own the hub; Node-RED is the extension when the automation outgrows the UI, and Nebula is how you reach the house from campus without a port forward. The discipline is the same whether the fleet is thirty substations or four rooms.

**Done when you can show:** an inventory with desired and observed state · one node built and publishing · one change deployed over the air with post-reboot proof · an ecosystem choice with a reason · a canary and rollback plan for the project.

**Constraints.** Pod router with the Module 2 broker. One class node per pod for the fleet show; your own StickS3 or Nano C6 for the studio. Everything else in Python or the firmware the LLM drafts. No cloud. **Secrets stay out of Git and out of screenshots.**

## 🧭 How it runs

Pod check-in: one artefact from Module 6. Rotate roles: driver, deployment terminal, inventory. Every task: **do** → **one source** → **one discussion**.

| # | Task | You produce | Discuss |
|---|---|---|---|
| 1 | **Fleet show** | Predictions and an inventory | "What did the command not prove?" |
| 2 | **Ecosystem map** | One table and one justified choice | "Which layer are you buying?" |
| 3 | **Device studio** | A sensor node on MQTT and in your dashboard (Node-RED or Home Assistant) | "What did the LLM get wrong?" |
| 4 | **One OTA** | OTA log, post-reboot proof, canary plan | "What did OTA require?" |
| ◇ | **Home lab** | HA + Node-RED + Nebula sketch | "Where does the overlay earn its place?" |

The order is a suggestion. If the board string is wrong, stop and ask. If no node is free, pair with a pod that has one - the diagnosis still works. The device studio is the longest block; the fleet show and the map are the briefing that makes it possible.

## The Build

### ★ Task 1 - The fleet show

The instructor updates the class fleet with IoTempower while you watch. One node is the **canary** and goes first. One node is offline. One change is rolled back. Do not touch anything - predict.

- Before each step, write down what the deploy will report, what the broker will show, and what the inventory will claim.
- After each step, compare. Which layer failed, which evidence decided it, and which rule would you adopt?
- Draw the inventory: the names you expect, and the ones that actually answer. Mark the difference as **drift**.
- You are not reproducing this on your own node today. You are watching one implementation of the discipline. Task 2 is about the others.

**Source (verified 2026-12-05):** [IoTempower - deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst) - what the command generates, what it uploads, and what it cannot prove.

**Discuss:** *"What did the command not prove?"*

### ★ Task 2 - The ecosystem map

- Fill one table: tool, layer, license, what it generates, what you still decide, when you would use it. Start from the [ecosystem map](./Z-resources-bank.md#ecosystem-map) in the resource bank, then verify one row against that project's own documentation.
- Mark the cells you could not verify. That column is worth more than a confident table.
- Answer three jobs in one line each: a home with Home Assistant, a thirty-node municipal fleet, a custom sensor on a Nano C6.
- Read the licenses: MIT, GPLv3, Apache-2.0, EPL-2.0. What changes if a company wants to ship the result?

**Source (verified 2026-12-05):** [Tasmota documentation](https://tasmota.github.io/docs/) for the flash-and-configure model and Berry; [ESPHome](https://esphome.io/) for the YAML model; [Home Assistant MQTT](https://www.home-assistant.io/integrations/mqtt/) for the hub model.

**Discuss:** *"Which layer are you buying?"*

### ★ Task 3 - Device studio

- Pick one sensor from the kit, or the DS18B20 from Module 5.
- Choose the board your instructor names: StickS3 or Nano C6. Both are supported; the C6 is not a fallback. Start from the baseline, not from a blank file.
- Prompt an LLM to add the sensor and publish `<node>/<device>`. Keep the Wi-Fi and MQTT values in the template. [Appendix C](#-appendix-c---the-device-studio-prompt) has a prompt you can adapt.
- Flash, watch the serial, publish, subscribe, and show the value in Node-RED. If Home Assistant is your hub, show it there instead and say what the hub added.
- Verify: read the generated code, name the pins, change one topic, and break one thing (wrong pin, wrong topic, sensor unplugged). Note what the board and the broker show.
- Write one line: what the LLM got wrong, or what you had to change. That line is the learning.

**Source (verified 2026-12-05):** [PlatformIO - Espressif 32](https://docs.platformio.org/en/latest/platforms/espressif32.html) for the board target and the upload; the baseline README for your board.

**Discuss:** *"What did the LLM get wrong?"*

### ★ Task 4 - One OTA

- With your chosen tool (IoTempower, ESPHome, Tasmota, or a PlatformIO/ArduinoOTA script), change one observable thing on the node you just built.
- Deploy over the air. Prove it: node name, change, command, time, and the **first message after the reboot**. A returning command is not proof.
- Write the topic contract next to it: `<node>/<device>` telemetry, `<node>/<device>/set` commands, one command that changes an output.
- Plan the project: which node is the canary, who deploys, what proves the change reached the fleet, and how you roll back.

**Source (verified 2026-12-05):** the OTA page of the tool you chose. For IoTempower: [deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst).

**Discuss:** *"What did OTA require?"*

### ◇ Stretch - Home lab

For a home with Home Assistant, draw the smallest path from a sensor to a dashboard and one automation:

- sensor → pod broker → Home Assistant (MQTT discovery) → dashboard. Node-RED handles the automation that the HA UI makes awkward. Nebula lets the campus browser reach the house without a port forward.
- Name one service you would integrate (calendar, presence, energy) and one failure you would test (broker restart, HA restart, the home uplink drops).
- State what Home Assistant does not do: it is a hub, not firmware; it does not replace the node or the broker.

**Source (verified 2026-12-05):** [Home Assistant MQTT integration](https://www.home-assistant.io/integrations/mqtt/) and [Node-RED](https://nodered.org/) - the hub and the extension. The resource bank's ecosystem map has the licensing and the Tasmota/ESPHome contrast.

**Discuss:** *"Where does the overlay earn its place?"*

## 🤖 Ask an LLM - then verify

- "Compare an IoTempower `setup.cpp`, an ESPHome YAML, and a Tasmota template for the same sensor. What is generated, what is declared, what is code?"
- "Design a topic namespace for a 30-node municipal fleet with telemetry and commands. What breaks when two nodes share a name?"
- "A node missed a rollout but is still publishing. What are the layers of failure, and in what order would you check them?"
- "I have Home Assistant at home. Design the smallest path from my M5Stack sensor to an HA dashboard and a Node-RED automation, including how I reach it from campus."

Wrong or vague answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Note the odd bits as you go - an MQTT discovery entity that appeared twice, a Tasmota Berry script that outgrew the rules, an OTA that timed out on the wrong Wi-Fi, a license that would block a product - and say them out loud at the break.

## ✅ Evidence

One paragraph plus artefacts: the inventory with desired/observed · the ecosystem table with one justified choice · the sensor node publishing and visible in your dashboard (Node-RED or Home Assistant) · the OTA log with post-reboot proof and the topic contract · the project's canary/rollback plan · (stretch) the home-lab path.

## 📚 Resources

One verified primary source per task, checked 2026-12-05.

**Watch - two questions in your log.** [Teaching the IoTempower Way](https://video.iotempower.us) - a demo of one framework, not the only way. *While watching:* (1) Which parts does the framework generate, and which does the student still decide? (2) What would you have to write yourself in a raw PlatformIO project?

- [IoTempower - deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst) - generation, serial and OTA (Tasks 1 and 4).
- [Ecosystem map](./Z-resources-bank.md#ecosystem-map) - the tool table with licenses and verified dates (Task 2).
- [Tasmota documentation](https://tasmota.github.io/docs/) - flash-and-configure, MQTT, rules, and Berry (Task 2).
- [ESPHome](https://esphome.io/) - declarative YAML firmware (Task 2).
- [Home Assistant MQTT](https://www.home-assistant.io/integrations/mqtt/) - the hub and MQTT discovery (Task 2 and the stretch).
- [PlatformIO - Espressif 32](https://docs.platformio.org/en/latest/platforms/espressif32.html) - board target, upload, monitor (Task 3).
- [Node-RED](https://nodered.org/) - the integration and automation layer (Task 3 and the stretch).
- The [resource bank](./Z-resources-bank.md) - the command cheat sheet, the tool gotchas, and the home-lab note.

---

## 📎 Appendix A - the fleet study

Read when a task makes you want it.

**Desired state, observed state, drift.** Fleet management is keeping a *desired state* for many devices, measuring the *observed state*, and noticing the difference. **Provisioning** is the first flash and the identity; **configuration** is what the node should do; **observed state** is what the broker and the node show; **drift** is the gap. A node that missed an update drifts even while it publishes. **Inventory** is how you answer *which node, where, doing what, running which definition?* without walking the building.

**What a host must provide.** A running service is not a service. It needs an **identity** (a name and address that do not change), a **supervisor** that restarts it (systemd, launchd, a container restart policy), a **log** someone can read, and a **health signal** (`$SYS` or an LWT topic) so the rest of the system can tell "quiet" from "dead". A laptop provides none of these reliably: it suspends, it roams, it leaves the room. That is the argument for a host that stays put in the project, not a preference.

**Layers, not competitors.** A firmware framework (IoTempower, ESPHome, Tasmota) decides how a node is configured and updated. A hub (Home Assistant, openHAB, FHEM) decides how the system is displayed and automated. Code (Arduino, PlatformIO) is what you write when the framework does not fit. They compose: a Tasmota plug, an ESPHome node, and an IoTempower node can publish to the same broker and appear in the same dashboard. The question is not which tool is best; it is which layer you are choosing and what it costs.

**What each tool generates.** IoTempower turns a `setup.cpp` declaration into a PlatformIO project with the device drivers and the MQTT runtime. ESPHome turns a YAML file into firmware with the same idea. Tasmota ships a fixed firmware and configures it through the web UI, MQTT, rules, or Berry. Arduino/PlatformIO is the blank file. The discipline is identical: one declaration, one identity, one update path, one proof.

**Declarative does not mean no code.** `setup.cpp` describes **what is attached**, not the boilerplate that keeps Wi-Fi and MQTT alive. The generated runtime supplies reconnects, publishing and the `<node>/<device>` convention. `system.conf` holds the credentials, which is why it stays out of Git. The same split appears in ESPHome: the YAML declares, the generated firmware runs.

**Rollout patterns.** **Canary** limits the blast radius to one node; **rolling** updates a few at a time; **all-at-once** is fast with no safety net. A deployment command that returns only means the upload was attempted - **observed behavior is the proof**. A node that is offline during the rollout is not updated, no matter what the command printed.

**What OTA requires.** A running OTA-capable firmware (from the first flash), reachability, stable power (a brownout mid-upload is how a node ends up half-updated), and a board and identity that match. The tool differs; the requirement does not.

**The recovery ladder** - cheapest first: power, link and broker; the node name and the topic it actually publishes; re-deploy the last known-good definition; USB and a serial flash; factory reset or bootloader recovery - with the instructor.

**The namespace is the fleet's API.** First segment: node identity. Next: device. `/set`: command direction. A wildcard cannot repair an inconsistent name, and renaming is an API change.

**Home Assistant is a hub, not firmware.** It consumes MQTT topics, adds entities and dashboards, and automates. Node-RED is the extension when the automation needs logic the HA UI makes awkward. IoTempower publishes topics that Home Assistant can discover, but check the current documentation before you promise a plug-and-play setup. The overlay is what makes a home lab reachable: a Nebula client on the home host or the pod router gives the campus a path without a port forward.

**Reuse.** The same stack installs on [Termux](https://github.com/iotempire/iotempower/blob/master/doc/installation.rst), so an old Android phone can be a node host, and an old laptop or a small server is a lab server. The class's sustainability angle is what you can keep alive, not what you buy.

## 📎 Appendix B - the commands (if you choose IoTempower)

**System and node templates**

```bash
cd ~/iot-systems
create_system_template pod<NN>
cd pod<NN>
create_node_template pod<NN>-node1
cd pod<NN>-node1
```

`system.conf` (keep out of Git):

```text
IOTEMPOWER_AP_NAME="pod<NN>"
IOTEMPOWER_AP_PASSWORD="<pod-wifi-password>"
IOTEMPOWER_MQTT_HOST="_gateway"
```

`node.conf` - the board string the instructor confirms:

```text
board="m5stickc plus2"
```

`setup.cpp` - a declaration, not a driver:

```cpp
out(led, ONBOARDLED).inverted().off();
button(home, BUTTON_HOME, "pressed", "released").inverted().debounce(10);
m5stickc_display(console, 2, 270);
```

**Deploy and verify**

```bash
deploy serial          # first flash, in the node folder
deploy                 # OTA, in the node folder
deploy pod<NN>-node1   # one node, from the system folder
```

**Topic map and checks**

```text
pod07-sensor/home       pressed | released
pod07-sensor/temp       23.4
pod07-alarm/led         on | off
pod07-alarm/led/set     on | off
```

```bash
mosquitto_sub -h 192.168.14.1 -t 'pod<NN>-*/#' -v
mosquitto_pub -h 192.168.14.1 -t 'pod<NN>-alarm/led/set' -m on
```

If you choose ESPHome or Tasmota, their own quickstart replaces this appendix. The evidence does not change: the first message after the reboot.

## 📎 Appendix C - the device studio prompt

Adapt the parts in angle brackets. Keep the baseline; ask for a change, not a rewrite.

```text
You are helping me add a <sensor> to a <board> with PlatformIO (Arduino framework).

Start from this baseline: <path or repository>. Keep Wi-Fi and MQTT values in
include/secrets.h; do not hard-code them.

The node must:
- connect to Wi-Fi and the MQTT broker, with a 20 s timeout and a visible status on
  the serial port;
- publish <node>/<device> as JSON every <interval> seconds;
- print [boot], [wifi], [mqtt], [alive] lines and never block the loop;
- tell me the exact pins, the library versions, and the board target;
- if the board is an ESP32-C6, use the core version that supports it and say which one.

Before you write code, list the pins and the library you will use. After the code,
list what I must verify on the board.
```

**Verification checklist.**

- Read the code. Can you name every pin and every library?
- Does the topic match the class contract, `<node>/<device>`?
- Change one constant and rebuild. Does it still work?
- Break one thing (wrong pin, wrong topic, sensor unplugged). What do the board and the broker show?
- Write one line: what did the LLM get wrong?
