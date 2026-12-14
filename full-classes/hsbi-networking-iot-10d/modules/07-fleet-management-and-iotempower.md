# Module 7 – IoT Frameworks: Demands, Devices, and the Quickstart

[← Back to Module 6](./06-industrial-protocols-and-bridging.md) | [Quick module index](./00-index.md) | [Next: Module 8 →](./08-final-project-studio.md)

**Mon 2026-12-14.** The P slot: write twelve demands, then run the quickstart. Checkpoint 2 (a short lane where each pod shows its Module 4–7 evidence) opens BS1; the comparison matrix fills the rest of BS1. BS2 is the project kickoff, which starts from the gap list in Task 4.

## 🎯 Learning Goals

1. Derive demands from a fleet case and put a reference next to each.
2. Run your own board through a framework quickstart: system, node, serial flash, one OTA.
3. Compare frameworks - and an AI agent alone - against the same demands, with evidence.
4. Name the gaps your project has to close.

## 📖 The Challenge - Thirty Nodes and One Ladder

**Stadtwerke Gütersloh** runs one M5Stack node in one substation, publishing temperature and pressure. Network operations lead **Petra Sommer** wants thirty nodes across four districts before the heating season, plus a monthly report for the city council. The council approved the hardware and refused a subscription.

The pilot firmware has the Wi-Fi password, the broker IP and the topic hard-coded. Every change means a ladder, a USB cable and a technician who is booked for forty minutes; the basement keys come from another department, and one district is a protected building where nothing may be drilled. One district still reads its energy data from a 1998 Modbus meter, another from a vendor gateway, and city IT forbids cloud endpoints in the substations while the vendor's dashboard is cloud-only.

Field engineer **Malik Yilmaz** found the first crack: twenty-eight of thirty names answer. Two nodes were cloned from the same image and publish under the same name, and when a spare replaced a dead node it kept the dead node's name. Then a node that had been offline for a week came back with the old threshold, and nobody noticed - the broker had a message and the dashboard had a number. The contractor who installed the pilot still knows the Wi-Fi password. The technician who would fix all of this retires in spring, and the council wants to know which firmware produced October's report.

*"How do I change a threshold on thirty devices without visiting thirty basements - how do I know which one did not get it - and how do I prove all of it in April?"*

**To be continued.** The night shift wants an alarm on the phone, the council a live map in the foyer, the auditor five years of history - wishes nobody has costed yet. And this is one case of several: your pod may take a seed from an earlier module - the greenhouse from Module 5, the warehouse on the overlay from Modules 3 and 4, the meter that speaks 1979 from Module 6, Lumenwerk's exhibition - or invent its own stakeholder. Task 1 starts with that choice.

## Overview

| # | Task | You produce | Discuss |
|---|---|---|---|
| 1 | Write the demands | Twelve numbered demands, each with an example | What does it give you, what would it take, and what if it is missing? |
| 2 | Quickstart, in parallel | One node on IoTempower, and ESPHome/Tasmota/MicroPython on the pod's other boards - 90 minutes | What did it write for you? |
| 3 | Judge the frameworks | The matrix, with the agent column | Which layer are you buying? |
| 4 | Your gap list | Three demands nothing here meets | What will you write yourself? |
| ◇ | Home lab | Home Assistant, Node-RED, overlay path | Where does the overlay earn its place? |

Every pod member flashes a board. Task 3 opens while Task 2 runs.

## The Build

### ★ Task 1 - Write the demands

1. **Read, refine, mark, 20-30 min.** Read the default case, or take a seed from an earlier module, or invent a stakeholder. Keep one named person and one deadline, and add one wish nobody has costed. Then mark every sentence that would be hard to implement at scale and write the reason next to it: money, time, people, or something you do not know how to do.
2. **Alone, 15-25 min.** Turn the highlights into ten demands. Mark must / should / nice - the nice ones are usually the wishes. Give each one a reference: a command, a tool, a protocol or a document you have used. Two models:

   | Demand | Reference |
   |---|---|
   | flash many boards without a cable | `deploy` over the air; ESPHome OTA |
   | keep secrets out of git | `system.conf` outside the repository |

3. **Pod, 15-20 min.** Merge to eight (pick the 8 strongest). Keep the reason and the reference.
4. **Class, 10-15 min.** Curate into the shared SciEbo document (or other mode that works in class): one section per pod, then a section "twelve demands" with the duplicates merged. Number them 1–12 and keep the numbers; they are the rows of the matrix. 
5. **Sort, then name.** Put each demand into one pile: runs on the device, runs on a server, organisational. The instructor names the piles afterwards.

**Read next:** [IoTempower - architecture](https://github.com/iotempire/iotempower/blob/master/doc/architecture.rst) - which of your words the framework already has. Your instructor might be willing to talk a bit about IoTempower here.

**Discuss:** *"Take your three strongest demands. For each: what does it give you, what would it take to build or buy - hours, money, skills you do not have yet - and what goes wrong if you leave it out?"*

### ★ Task 2 - Quickstart, in parallel

90 minutes, two 45-minute slots. Every member takes a board.

1. **Role Q - IoTempower**, on an M5StickC (Plus, Plus2 or S3) or any ESP32. Follow the quickstart and its first- and second-node tasks; [Appendix B](#-appendix-b---the-quickstart-mapped-to-the-class) maps them to the class. The template is a generic ESP32 with an LED and a button; the Sticks are what you get when you change `board=` and add the display line.
2. **Other roles - one framework each** on another ESP32: **ESPHome** (YAML, then OTA), **Tasmota** (flash once, then web UI, MQTT, rules), **MicroPython** (`mpremote` plus `umqtt.simple`). Same target: one value out, one command in.
3. **Pod report, 10 min.** One minute per role: what ran, and what the framework wrote that you would otherwise have written.
4. **Start Task 3 now.** Open the matrix when your first value reaches the broker and fill rows as you work.

The instructor circulates: OTA on the class fleet, internals opened on request, history at the board.

**Read next:** [IoTempower - Quickstart](https://github.com/iotempire/iotempower/blob/master/doc/quickstart.rst).

**Discuss:** *"What did the framework write that you would otherwise have written?"*

### ★ Task 3 - Judge the frameworks

Rows: demands 1–12. Columns: each framework your pod touched, plus a required column **AI agent alone (prompt per node)**. That column is the comparison this session is built around: one prompt per node against a framework, judged on the same twelve demands. It answers what a framework adds on top of the prompt.

1. Mark met / partly / no, and write the evidence: the command, the file, or the message on the broker. For the agent column, the evidence is what you would have to prompt and what you would have to check.
2. Mark what you could not verify with `?`. An honest `?` beats a guess.
3. Add the license (MIT, GPLv3, Apache-2.0, EPL-2.0) and one sentence on what changes if a company ships this.
4. Three minutes per column in the room.

**Read next:** the [ecosystem map](./Z-resources-bank.md#ecosystem-map) for tool, layer and license.

**Discuss:** *"Which layer are you buying?"*

### ★ Task 4 - Your gap list

1. Three demands your project needs that no column meets, or meets only with work you would do yourself.
2. The framework you would bet on, in one line.
3. What you will write yourself, and what you will not.

The kickoff after this task starts from these three lines: [Module 8](./08-final-project-studio.md).

**Discuss:** *"What will you write yourself?"*

### ◇ Stretch - Home lab

1. **Home Assistant:** add the MQTT integration, point it at the pod broker, and get your node's value in as an entity - discovery if it appears, manual YAML if not.
2. **Node-RED:** one flow on that value - a threshold, a notification, or a command back to the node.
3. **Read, do not install:** FHEM and openHAB - one paragraph each on what they are and why you would choose one.
4. **Overlay, then one failure:** draw how you reach this home from campus (Nebula on the home host or the pod router, and the firewall rule); then restart the broker or HA, or pull the uplink. What comes back alone, and what does the dashboard show?

**Read next:** [Home Assistant MQTT](https://www.home-assistant.io/integrations/mqtt/), [Node-RED](https://nodered.org/), [FHEM](https://fhem.de/), [openHAB](https://www.openhab.org/).

## ✅ Evidence

- The twelve demands with their examples, as they stand in the SciEbo document.
- Your quickstart log: install, system, node, serial flash, one OTA, and one line on what the framework generated.
- The matrix, including the agent column, with every `?` marked.
- The three gaps and the framework you would bet on.

---

## 📎 Appendix A - the fleet study

**Desired state, observed state, drift.** Fleet management keeps a desired state for many devices, measures the observed state, and notices the gap. A node that missed an update drifts while it publishes.

**Layers, not competitors.** A firmware framework (IoTempower, ESPHome, Tasmota) decides how a node is configured and updated. A hub (Home Assistant, openHAB, FHEM) decides how the system is displayed and automated. Code is what you write when the framework does not fit. They compose on one broker.

**What each tool generates.** IoTempower turns a `setup.cpp` declaration into a PlatformIO project with drivers and the MQTT runtime. ESPHome turns YAML into firmware. Tasmota ships a fixed firmware and configures it through the web UI, MQTT, rules or Berry. Arduino/PlatformIO is the blank file.

**Rollout and OTA.** Canary limits the blast radius to one node, rolling updates a few at a time, all-at-once has no net. A deploy that returns only means the upload was attempted; the first message after the reboot is the proof. OTA needs an OTA-capable firmware from the first flash, reachability, stable power, and a matching board and identity.

**Recovery ladder, cheapest first.** Power, link and broker · the node name and the topic it actually publishes · redeploy the last known-good definition · USB and serial flash · factory reset or bootloader recovery.

## 📎 Appendix B - the quickstart mapped to the class

**Board strings and what to observe.** The value is the node type under `lib/node_types/`.

| Board | `board=` | Use for the example |
|---|---|---|
| M5StickC Plus / Plus2 | `m5stickc_plus` / `m5stickc_plus2` | `ONBOARDLED` 10, `BUTTON_HOME` 37; `m5stickc_display` |
| M5StickC S3 | `m5sticks3` | no `ONBOARDLED`; `BUTTON_A` 11 and the display |
| Nano C6 | `m5nanoc6` | `ONBOARDLED` 7, button 9; `rgb_onboard(rgb)` for the RGB LED |
| generic ESP32 | `esp32dev` / `esp32minikit` | `ONBOARDLED` 2, any free GPIO for the button |

The quickstart's template assumes a generic ESP32 with an LED and a button. On boards without a plain LED, use the display or the RGB device; on every board, one observable output and one input are enough.

**Install and activate**

```bash
curl -L https://now.iotempower.us | bash -     # then open a new terminal
iot                                            # prompt changes to IoT
iot install --fix-serial                       # once, if deploy cannot open /dev/ttyACM*
```

**System and node**

```bash
cd ~/iot-systems
create_system_template pod<NN>
cd pod<NN>
create_node_template pod<NN>-node1
cd pod<NN>-node1
```

`system.conf`, kept out of Git:

```text
IOTEMPOWER_AP_NAME="pod<NN>"
IOTEMPOWER_AP_PASSWORD="<pod-wifi-password>"
IOTEMPOWER_MQTT_HOST="_gateway"
```

`_gateway` is the pod router, the broker from Module 2. If the broker runs on your laptop (`iot x mqtt_starter scanif`), put that IP here instead.

`node.conf`: the board string from the table.

`setup.cpp` on a generic ESP32:

```cpp
out(led, ONBOARDLED).inverted().off();
button(btn, 4, "pressed", "released").debounce(10);   // 4 = any free GPIO on this board
```

`setup.cpp` on a StickC or S3:

```cpp
button(home, BUTTON_HOME, "pressed", "released").inverted().debounce(10);
m5stickc_display(console, 2, 270);
```

**Flash once, then over the air**

```bash
deploy serial      # cable in
deploy             # no cable
```

```bash
mosquitto_sub -h 192.168.14.1 -t 'pod<NN>-*/#' -v
mosquitto_pub -h 192.168.14.1 -t 'pod<NN>-node1/led/set' -m on
```

**What it generated.** After the first compile, open `build/` and list what you did not write: the PlatformIO project, `devices_generated.h`, the MQTT runtime and reconnects. That list is one matrix column.

**When it fails, in this order:** the IoT prompt · `/dev/ttyACM*` permissions · the board string · access-point name and password · the broker host · the first flash must be serial before OTA works.

ESPHome, Tasmota and MicroPython have their own quickstarts; use those. The evidence is the same: the first message after the reboot.

## 📎 Appendix C - optional: compare with an agent

Only if your pod is ahead. Two ways to use an agent here, both compared against what you already ran.

**Prompts for the matrix** (paste one, then verify the answer against your own evidence):

```text
Compare an IoTempower setup.cpp, an ESPHome YAML and a Tasmota template for
<board>. What is generated, what is declared, what is code?

Design a topic namespace for a 30-node municipal fleet with telemetry and
commands. What breaks when two nodes share a name?

A node missed a rollout but is still publishing. List the layers of failure, in
the order you would check them.
```

**Extend your node** (keep the generated project):

```text
I am extending an IoTempower node at <path>, board <board string>.
Keep the framework's generated project; do not rewrite it.

Add <device> and have it publish to <node>/<device>. Declare it in setup.cpp in the
style of the existing lines. Tell me the exact pins and the device type name from
IoTempower's own device list, what the framework generates, and how to prove it on
the broker after deploy.

Do not invent a device type. If it does not exist in lib/node_types, say so.
```

**Check the answer:**

- Can you name every pin and device type in the declaration?
- Does the topic match `<node>/<device>`?
- Change one constant, deploy, and watch the reboot.
- Break one thing - wrong pin, wrong topic, unplugged device. What do the board and the broker show?
- Write one line: what did the agent get wrong?
