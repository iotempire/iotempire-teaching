# Module 7 – IoT Frameworks: Demands, Devices, and the Quickstart

[← Back to Module 6](./06-industrial-protocols-and-bridging.md) | [Quick module index](./00-index.md) | [Next: Module 8 →](./08-final-project-studio.md)

**Course placement:** Mon 2026-12-14. The 08:30–11:30 P slot is frameworks: write the demands, then run the IoTempower quickstart on your own board while the rest of the pod explores one other framework in parallel. Checkpoint 2 runs at the start of the first BS slot; the rest of BS1 finishes the comparison matrix. The BS2 slots are the project kickoff, and the gap list from Task 4 feeds it. There is no device studio today - getting the S3 and the C6 fully supported and writing your own firmware happens in the later coding session.

## 🎯 Learning Goals

1. Turn a fleet problem into a written list of demands, each with the reason it exists.
2. Run your own board through a framework quickstart - system, node, first flash, over-the-air change - and say what the framework generated and what you still decided.
3. Compare one other framework against the same demands, in parallel with your pod, and check off what it meets with evidence.
4. Choose with evidence for your project and name the demands nothing here meets.

## 📖 The Challenge - Thirty Nodes and One Ladder

**Stadtwerke Gütersloh** has a successful pilot: one M5Stack node in one substation, publishing temperature and pressure to a local broker. Network operations lead **Petra Sommer** now wants thirty nodes across four districts before the heating season, plus a monthly report for the city council that nobody wants to assemble by hand.

The pilot firmware has the Wi-Fi password, the broker IP and the topic string hard-coded; every change means a ladder, a USB cable and a technician in a basement. The technician is booked for forty minutes per visit, the basement doors need a key from a different department, and one of the four districts is a protected building where nothing may be drilled.

Field engineer **Malik Yilmaz** found the first crack: the inventory has thirty rows, but only twenty-eight names answer on the broker. Two nodes were cloned from the same image and publish under the same name; one still reports the old threshold. Then the second crack: a node that had been offline for a week came back with the old threshold, and nobody noticed, because the broker had a message and the dashboard had a number.

Petra's question is operational: *"How do I change a threshold on thirty devices without visiting thirty basements - and how do I know which one did not get it?"*

**The same problem at home.** A home lab has the same shape at a smaller scale: a few sensors, a broker, a dashboard, and a service that should come back after a reboot. If you run Home Assistant, you already own the hub; Node-RED is the extension when the automation outgrows the UI, and Nebula is how you reach the house from campus without a port forward.

**Done when you can show:** a numbered list of demands you wrote yourself, each with an example · one board through the quickstart, publishing, and changed once over the air · one other framework judged against the same demands, with evidence · a matrix with the cells you could not verify marked · three demands your project needs that nothing here meets.

**Constraints.** Pod router with the Module 2 broker. One board per pod: the S3 or the Nano C6 if the board support landed, otherwise the M5StickC Plus. Every pod member takes one role in Task 2 - nobody watches. No cloud. **Secrets stay out of Git and out of screenshots.**

## The question that runs through the whole day

**"Why not just prompt each node's firmware with an AI agent and be done?"** It is a serious question, and it comes back in every task. An agent can write one node's sketch faster than any framework can be learned. What it does not do by itself is keep a *contract* across thirty nodes - the same topic shape, the same identity, the same update path, the same proof after a reboot - and it cannot tell you which of the thirty missed the change.

Keep one line per task: where did the agent help, and where did the framework? By the end you should be able to say exactly which of your twelve demands an agent answers on its own, and which ones it only makes faster.

## 🧭 How it runs

Rotate roles: one driver for the quickstart, one researcher per other framework, one timekeeper who keeps the matrix. Every task: **do** → **one source** → **one discussion**. The challenge and the question above are read at the start of Task 1, not skimmed.

| # | Task | You produce | Discuss |
|---|---|---|---|
| 1 | **Write the demands** | A numbered list of twelve demands | "Which demand would you pay for?" |
| 2 | **Quickstart, in parallel** | One node through a framework, and two more frameworks run by the same pod - 90 minutes, two slots | "What did it write for you?" |
| 3 | **Judge the frameworks** | The matrix against your own numbers | "Which layer are you buying?" |
| 4 | **Your gap list** | Three unmet demands and your bet | "What will you write yourself?" |
| ◇ | **Home lab** | HA + Node-RED + Nebula sketch | "Where does the overlay earn its place?" |

The parallel split is the point: with one board and two slots, a pod that runs one process learns one tool; a pod that splits learns three. Nobody watches. Task 3 opens while Task 2 runs, because the matrix is a log, not an exam.

## The Build

### ★ Task 1 - Write the demands

Read first, then write, then curate.

- **Mark what is hard, 10-15 min.** Read the challenge above again (and skim [Appendix A](#-appendix-a---the-fleet-study) if you want the vocabulary later). Underline every sentence you would not want to implement, especially at scale, and write the reason next to it: money, time, people, or a thing you do not yet know how to do. Those marks are your raw material, not a summary.
- **Alone, 15-25 min.** Turn the marks into ten things you want from an IoT framework. Mark each must / should / nice, and give each one **a small reference or example** - a command, a tool, a document, or a protocol you have already used - so the demand is not an opinion. The starter table below is a model, not a checklist.
- **In the pod, 15-20 min.** Merge to eight: drop duplicates, keep the reason and the example. Agree on one line per demand.
- **Class, 10-15 min.** Curate, do not vote. Everyone adds their demands to the **shared SciEbo document** for this session: one section per pod, duplicates merged, the example kept. The document ends with twelve numbered demands - **number them 1-12 and keep the numbers**; they are the rows of every check-off from here. If multi-user editing fails, one pod owns the document, everyone else sends three lines into the room chat, and the instructor is told immediately.
- **Sort before naming.** Put each demand into one of three piles yourself: what runs on the device, what runs on a server, what is about the organisation. The instructor supplies the vocabulary - device framework, integration framework, operations - after the piles exist.

| Starter demand | Example or reference |
|---|---|
| flash many boards without a cable | `deploy` over the air; ESPHome OTA; Tasmota's web update |
| one file per node, not one image per node | `setup.cpp` and `node.conf`; an ESPHome YAML |
| a stable, unique identity per node | the node name on the broker; ESP-NOW MAC; Modbus slave id |
| know what is running where | an inventory; `$SYS/broker/clients`; a discovery topic |
| change one value on thirty nodes | a threshold in `node.conf`, one deploy |
| roll back a bad change | the last known-good definition, redeployed |
| keep secrets out of Git | `system.conf` outside the repo; a git-ignored `secrets.h` |
| work without internet | the local broker from Module 2; local DNS |
| see it without writing a UI | a Node-RED dashboard; Home Assistant |
| test before the fleet | a canary node, the idea you met in Module 6 |
| cost and license | MIT against GPLv3; a €6 board against a €600 controller |
| an agent per node - why not? | one prompt per device against one contract for thirty |

**Source (verified 2026-12-11):** [IoTempower - architecture](https://github.com/iotempire/iotempower/blob/master/doc/architecture.rst) - read it after your list, to see which of your words the framework already has and which it does not.

**Discuss:** *"Which demand would you pay for, and which would you rather write yourself?"*

### ★ Task 2 - Quickstart, in parallel

One board per pod, **about 90 minutes - two 45-minute slots** - and three roles. The quickstart is the same for the whole room; the other frameworks are not.

- **Role Q - the quickstart (one per pod, on the pod's board).** Install and activate (`curl -L https://now.iotempower.us | bash -`, then `iot`), `create_system_template pod<NN>`, `create_node_template`, fill `system.conf` with the pod Wi-Fi and `IOTEMPOWER_MQTT_HOST="_gateway"`, set `board=` in `node.conf` (the board strings are in [Appendix B](#-appendix-b---the-quickstart-mapped-to-the-class)), declare an LED, a button and the display in `setup.cpp`, `deploy serial` once, then change one thing and `deploy` over the air. Watch the topic on `mosquitto_sub`.
- **Roles E, T, M - one other framework each.** The same hour with **ESPHome** (YAML, then OTA), **Tasmota** (flash once, then the web UI, MQTT and rules), or **MicroPython** (`mpremote` plus `umqtt.simple`). Same target: the board publishes one value and takes one command.
- **Pod report, 10 min.** Each role shows what it got running, and gives the others one line: what the framework wrote that they would otherwise have written.
- **Task 3 runs alongside - start it now.** Do not wait for the report. Open the matrix as soon as your first value is on the broker and fill your rows while you work: the matrix is the **log of what you did**, not a test at the end. The second 45-minute slot is a good place to finish it.
- **The day's question, in this task:** you could have prompted an agent for this node and skipped the install. Write one line on what the quickstart gave you that the prompt would not have - and one on what you would still prompt.
- **The instructor circulates.** OTA on the class fleet in front of you, internals opened on request, and the history questions answered at the board - ask, do not wait for a slide.

**Source (verified 2026-12-11):** [IoTempower - Quickstart](https://github.com/iotempire/iotempower/blob/master/doc/quickstart.rst) - installation, system, node, serial flash, and the services. The other three frameworks have their own quickstart; use it, not this module.

**Discuss:** *"What did the framework write that you would otherwise have written?"*

### ★ Task 3 - Judge the frameworks

- Take demands 1-12 from Task 1 as the rows. For each framework your pod touched, write met / partly / no and the **evidence**: the command, the file, the message on the broker. Add your rows to the same SciEbo document, in its matrix section.
- If you want, add one extra column: **could an agent do this per node?** met / partly / no. It is the honest version of the question the day started with.
- Mark what you could not verify with `?`. Same rule as Module 6: an honest matrix beats a confident one.
- Add the license (MIT, GPLv3, Apache-2.0, EPL-2.0) and one sentence: what changes if a company ships the result.
- Three minutes per framework in the room; the rest of the class fills the same rows and asks for the evidence.

**Source (verified 2026-12-11):** the [ecosystem map](./Z-resources-bank.md#ecosystem-map) - tool, layer and license with the date each was checked - plus each framework's own documentation for the row you are asked to defend.

**Discuss:** *"Which layer are you buying?"*

### ★ Task 4 - Your gap list

- Three demands your project needs that no framework here meets, or meets only with work you would have to do yourself.
- The framework you would bet on, and the one line why.
- The one thing you will write yourself, and the one thing you will not.
- This list is the first page of your project requirements. **The kickoff follows this task**: take the three lines into [Module 8](./08-final-project-studio.md), where the story, the team and the requirement list are built - your gap list is what makes the requirements concrete instead of aspirational.

**Source (verified 2026-12-11):** [IoTempower - deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst) - what a deploy generates and what it still cannot prove, which is usually where a gap turns up.

**Discuss:** *"What will you write yourself?"*

### ◇ Stretch - Home lab

Small and concrete: your node, a hub, and one automation.

- **Home Assistant.** Add the MQTT integration, point it at the pod broker, and get your node's value in as an entity - discovery if it appears, manual YAML if it does not. Screenshot the entity, not the login page.
- **Node-RED.** One flow on that value: a threshold, a notification, or a command back to the node. Say what the flow does that the HA UI made awkward.
- **Read, do not install: FHEM and openHAB.** One paragraph each - what they are, who runs them, and one reason you would choose either over Home Assistant, or not.
- **The overlay.** Draw how you would reach this home from campus: Nebula on the home host or on the pod router, the one firewall rule that has to exist, and what you cannot reach without it.
- **One failure.** Restart the broker or Home Assistant, or pull the uplink. What comes back by itself, what needs a hand, and what does the dashboard show while it is down?

**Source (verified 2026-12-11):** [Home Assistant MQTT integration](https://www.home-assistant.io/integrations/mqtt/), [Node-RED](https://nodered.org/), [FHEM](https://fhem.de/), [openHAB](https://www.openhab.org/). Home Assistant is a hub, not firmware: it does not replace the node or the broker.

**Discuss:** *"Where does the overlay earn its place?"*

## 🤖 Ask an LLM - then verify

- "Compare an IoTempower `setup.cpp`, an ESPHome YAML, and a Tasmota template for the same board. What is generated, what is declared, what is code?"
- "Design a topic namespace for a 30-node municipal fleet with telemetry and commands. What breaks when two nodes share a name?"
- "A node missed a rollout but is still publishing. What are the layers of failure, and in what order would you check them?"
- "I have Home Assistant at home. Design the smallest path from my M5Stack sensor to an HA dashboard and a Node-RED automation, including how I reach it from campus."

Wrong or vague answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Note the odd bits as you go - a board that needs a different string than the documentation says, an OTA that timed out because the node was on the other access point, a framework that generated more than you expected, a license that would block a product - and say them out loud at the break.

## ✅ Evidence

One paragraph plus artefacts: the numbered demands list with the reasons and **one example per demand**, as it stands in the SciEbo document · the quickstart log (install, system, node, first serial flash, one OTA) and the one line on what it generated · the matrix for the frameworks your pod touched, with the `?` cells marked · the three gaps and your bet.

## 📚 Resources

One verified primary source per task, checked 2026-12-11.

**Watch - two questions in your log.** [Teaching the IoTempower Way](https://video.iotempower.us) - a demo of one framework, not the only way. *While watching:* (1) Which parts does the framework generate, and which does the student still decide? (2) What would you have to write yourself in a raw PlatformIO project?

- [IoTempower - Quickstart](https://github.com/iotempire/iotempower/blob/master/doc/quickstart.rst) - installation, system, node, first flash, services (Task 2).
- [IoTempower - architecture](https://github.com/iotempire/iotempower/blob/master/doc/architecture.rst) - the words for what you asked for (Task 1).
- [IoTempower - deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst) - generation, serial, OTA, and what it cannot prove (Task 4).
- [ESPHome](https://esphome.io/) - declarative YAML firmware and its own quickstart (Task 2, role E).
- [Tasmota documentation](https://tasmota.github.io/docs/) - flash once, configure in the web UI, MQTT, rules, Berry (Task 2, role T).
- [MicroPython](https://docs.micropython.org/) and [`mpremote`](https://docs.micropython.org/en/latest/reference/mpremote.html) - the board as a Python runtime (Task 2, role M).
- [Ecosystem map](./Z-resources-bank.md#ecosystem-map) - the tool table with licenses and verified dates (Task 3).
- [Home Assistant MQTT](https://www.home-assistant.io/integrations/mqtt/) - the hub and MQTT discovery (the stretch).
- [Node-RED](https://nodered.org/) - the integration and automation layer (the stretch).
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

## 📎 Appendix B - the quickstart mapped to the class

**Board strings.** The node type is the directory name under `lib/node_types/`. Confirm the string with the instructor before you write it - a wrong string fails at compile time, not at run time.

| Board | `board=` | Note |
|---|---|---|
| M5StickC Plus (the fallback) | `m5stickc_plus` | `ONBOARDLED` 10, `BUTTON_HOME` 37, `BUZZER` 2; use this if the S3 support is not ready |
| M5StickC Plus2 | `m5stickc_plus2` | same shape as the Plus |
| M5StickC S3 | the string the instructor confirms | support is being added for this run - do not guess it |
| Nano C6 | `esp32_c6_devkitm_1` | pin map from the Nano documentation |
| any other ESP32 | `esp32dev` | |

**Install and activate**

```bash
curl -L https://now.iotempower.us | bash -     # new terminal afterwards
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

`system.conf` (keep out of Git):

```text
IOTEMPOWER_AP_NAME="pod<NN>"
IOTEMPOWER_AP_PASSWORD="<pod-wifi-password>"
IOTEMPOWER_MQTT_HOST="_gateway"
```

`_gateway` is the pod router - the broker you used in Module 2. If you start the broker on your laptop instead (`iot x mqtt_starter scanif`), put the laptop's IP here.

`node.conf` - the board string from the table above.

`setup.cpp` - a declaration, not a driver:

```cpp
out(led, ONBOARDLED).inverted().off();
button(home, BUTTON_HOME, "pressed", "released").inverted().debounce(10);
m5stickc_display(console, 2, 270);
```

**First flash, then over the air**

```bash
deploy serial      # once, with the cable in
deploy             # after the change, no cable
```

```bash
mosquitto_sub -h 192.168.14.1 -t 'pod<NN>-*/#' -v
mosquitto_pub -h 192.168.14.1 -t 'pod<NN>-node1/led/set' -m on
```

**What it generated.** After the first compile, open `build/` and list what you did **not** write: the PlatformIO project, `devices_generated.h`, the MQTT runtime with reconnects and the topic convention. That list is the answer to Task 2's discussion and one column of the matrix.

**When it fails, in this order:** the IoT prompt (`iot` first) · `/dev/ttyACM*` permissions (`iot install --fix-serial`, then log out and in) · the board string · the AP name and password · the broker host (`_gateway` works only from the pod LAN) · the first flash must be serial, OTA needs it to have happened.

If you choose ESPHome, Tasmota or MicroPython for your role, their own quickstart replaces this appendix. The evidence does not change: the first message after the reboot.

## 📎 Appendix C - the optional extend-with-an-agent prompt

Only if your pod got through Task 2 early. Adapt the angle brackets; keep the generated project.

```text
I am extending an IoTempower node at <path>, board <board string>.
Keep the framework's generated project; do not rewrite it.

Add <device> and have it publish to <node>/<device>. Declare it in setup.cpp in the
style of the existing lines. Tell me:
- the exact pins and the device type name from IoTempower's own device list;
- what the framework generates for it, and what I still have to declare;
- how to prove it on the broker after deploy.

Do not invent a device type. If it does not exist in lib/node_types, say so plainly.
```

**Verification checklist.**

- Read the declaration. Can you name every pin and every device type?
- Does the topic match the class contract, `<node>/<device>`?
- Change one constant and `deploy`. Does it still work, and did you see the reboot?
- Break one thing (wrong pin, wrong topic, device unplugged). What do the board and the broker show?
- Write one line: what did the LLM get wrong?
