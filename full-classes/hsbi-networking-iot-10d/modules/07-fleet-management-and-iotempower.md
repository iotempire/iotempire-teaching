# Module 7 – Fleet Management & the Pod as a System

[← Back to Module 6](./06-industrial-protocols-and-bridging.md) | [Quick module index](./00-index.md) | [Next: Module 8 →](./08-final-project-studio.md)

**Course placement:** Mon 2026-12-14, the 08:30–11:30 P slot. Today your pod becomes a small system: a Python service that survives its host, one node declared and updated over the air, and the fleet argument from a demonstration. **The Raspberry Pis are handed out in the project, not today** — first you have to feel why you want one.

## 🎯 Learning Goals

1. Inventory a pod's system: what runs where, and what is desired versus observed.
2. Give a service a home — identity, restart, a known address, a health signal — and name what a laptop cannot provide.
3. Declare one node and deploy one change over the air; explain what the framework generated.
4. Diagnose drift and recovery from the broker, the logs and the inventory.

## 📖 The Challenge — Thirty Nodes and One Ladder

**Stadtwerke Gütersloh** has a successful pilot: one M5Stack node in one substation, publishing temperature and pressure to a local broker. Network operations lead **Petra Sommer** now wants thirty nodes across the city. The pilot firmware has the Wi-Fi password, the broker IP and the topic string hard-coded; every change means a ladder, a USB cable and a technician in a basement.

Field engineer **Malik Yilmaz** found the first crack: the inventory has thirty rows, but only twenty-eight names answer on the broker. Two nodes were cloned from the same image and publish under the same name; one still reports the old threshold. Petra's question is operational: *"How do I change a threshold on thirty devices without visiting thirty basements — and how do I know which one did not get it?"*

**Done when you can show:** an inventory with desired and observed state · one of your services running under a restarting supervisor with a health topic · one node declared and one change deployed over the air, with post-reboot proof · a diagnosis note that names the layer and the rule.

**Constraints.** Pod router with the Module 2 broker. One class node for the deployment. Everything else in Python on your own machine. No cloud. **`system.conf` holds the Wi-Fi password: keep it out of Git and redact it in screenshots.**

## 🧭 How it runs

Pod check-in: one artefact from Module 6. Rotate roles: driver, deployment terminal, inventory. Every task: **do** → **one source** → **one discussion**.

| # | Task | You produce | Discuss |
|---|---|---|---|
| 1 | **The pod as a system** | Inventory + a service that restarts | "What does a laptop not provide?" |
| 2 | **Declare one node** | `system.conf`, `node.conf`, `setup.cpp`; USB flash | "What did you declare, and what was generated?" |
| 3 | **One change over the air** | OTA log + post-reboot proof | "What did OTA require?" |
| 4 | **Fleet drill** | Diagnosis note + the project's canary plan | "What would you have missed?" |
| ◇ | **Roll back** | Two deploy logs and the before/after behaviour | "What did it cost?" |

The order is a suggestion. If the board string is wrong, stop and ask. If no node is free, pair with a pod that has one — the diagnosis still works.

## The Clinic

### ★ Task 1 — The pod as a system

- Draw what runs where: router and broker, your services, Node-RED, the nodes.
- Now mark two things separately: what you can watch working right now, and what your plan says should be running. The first is the **observed** state; the second is the **desired** state.
- Run your Module 4 integrator or bridge on purpose; watch the stream on `mosquitto_sub`.
- Now break the host: suspend the laptop, close the lid, drop Wi-Fi. What does the broker show (last will, retained value)? What does the dashboard show? What did your inventory claim?
- Restart it the way your OS offers — systemd, launchd, Task Scheduler, a supervisor — or pair with someone who has one. The requirement matters more than the tool.
- Write the four things a service host must provide. You will hand that list to the project next week; it is the specification for the Pi.

**Source (verified 2026-11-30):** [systemd.service](https://www.freedesktop.org/software/systemd/man/latest/systemd.service.html) — what a service unit actually declares: `Type`, `Restart`, `After`, `Wants`, and why "it runs in my terminal" is not a service.

**Discuss:** *"What does a laptop not provide?"*

### ★ Task 2 — Declare one node

- Create the system folder; set Wi-Fi and broker in `system.conf` (`_gateway` is the router that gave you the default route).
- Create the node folder; set the board string your instructor confirms. Do not guess it.
- Declare the devices in `setup.cpp` — a name, a device type, its parameters.
- `deploy serial`; watch compile → upload → reboot → Wi-Fi → first MQTT message.
- Open `build/src/devices_generated.h` and find the drivers that came from your three lines.

**Source (verified 2026-11-30):** [IoTempower — quickstart](https://github.com/iotempire/iotempower/blob/master/doc/quickstart.rst) — install, system template, first node, first flash.

**Discuss:** *"What did you declare, and what did IoTempower generate?"*

### ★ Task 3 — One change over the air

- Unplug the USB cable; power the node elsewhere; confirm it still publishes.
- Make one observable change (a second button, the temperature device, a debounce interval) and run `deploy`.
- Prove it: node name, change, command, time, and the **first message after the reboot**. A returning command is not proof.
- Write the topic contract next to it: `<node>/<device>` telemetry, `<node>/<device>/set` commands, one command that changes an output.

**Source (verified 2026-11-30):** [IoTempower — deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst) — generation, PlatformIO, serial and OTA upload, and what the node needs to accept an update.

**Discuss:** *"What did OTA require, and who owns this topic?"*

### ★ Task 4 — Fleet drill

The instructor runs the demonstration on two nodes: the change goes to one node first, and to the other only after it worked — that first node is the **canary**. One step is broken on purpose (a wrong board string, a node that is offline, a copied name). Do not touch anything — predict.

- Before each step, write down what the deploy will report, what the broker will show, and what the inventory will claim.
- After it: which layer failed, which evidence decided it, and which rule you would adopt.
- Then plan the project: which node is the canary, who deploys, and what proves the change reached the fleet.

**Source (verified 2026-11-30):** [IoTempower — architecture](https://github.com/iotempire/iotempower/blob/master/doc/architecture.rst) — system, node and device, and why the node folder rather than the flashed binary is the source of truth.

**Discuss:** *"What would you have missed?"*

### ◇ Stretch — Roll back

Deploy a visible change, verify it, revert the definition, deploy again. Capture both logs and the behaviour before, during and after. What did the rollback cost in time, attention and risk?

## 🤖 Ask an LLM — then verify

- "Compare an IoTempower `setup.cpp` with a raw Arduino MQTT sketch. Which boilerplate is generated, which decisions remain?"
- "Design a topic namespace for a 30-node municipal fleet with telemetry and commands. What breaks when two nodes share a name?"
- "A node missed a rollout but is still publishing. What are the layers of failure, and in what order would you check them?"

Wrong or vague answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Note the odd bits — an old topic that survived a rename, an OTA that timed out on the wrong Wi-Fi, a board string that built but did not behave, a service that died with its terminal — and say them out loud at the break.

## ✅ Evidence

One paragraph plus artefacts: the inventory with desired/observed · the service unit (or equivalent) and its health topic · the OTA log with post-reboot proof and the topic contract · the diagnosis note with its rule · the project's canary plan.

## 📚 Resources

One verified primary source per task, checked 2026-11-30.

**Watch — two questions in your log.** [Teaching the IoTempower Way](https://video.iotempower.us) (talk). *While watching:* (1) Which parts does the framework generate, and which does the student still decide? (2) What would you have to write yourself in a raw PlatformIO project?

- [systemd.service](https://www.freedesktop.org/software/systemd/man/latest/systemd.service.html) — what a service unit declares (Task 1).
- [IoTempower — quickstart](https://github.com/iotempire/iotempower/blob/master/doc/quickstart.rst) — template to first flash (Task 2).
- [IoTempower — deployment process](https://github.com/iotempire/iotempower/blob/master/doc/deployment-process.rst) — generation, serial and OTA (Task 3).
- [IoTempower — architecture](https://github.com/iotempire/iotempower/blob/master/doc/architecture.rst) — system, node, device (Task 4).
- [IoTempower — FAQ](https://github.com/iotempire/iotempower/blob/master/doc/faq.rst) — known failure modes.
- [IoTempower](https://github.com/iotempire/iotempower) · [iotempower.us](https://iotempower.us/) — the project and its teaching material.

---

## 📎 Appendix A — the fleet study

Read when a task makes you want it.

**Desired state, observed state, drift.** Fleet management is keeping a *desired state* for many devices, measuring the *observed state*, and noticing the difference. **Provisioning** is the first flash and the identity; **configuration** is what the node should do; **observed state** is what the broker and the node show; **drift** is the gap. A node that missed an update drifts even while it publishes. **Inventory** is how you answer *which node, where, doing what, running which definition?* without walking the building.

**What a host must provide.** A running service is not a service. It needs an **identity** (a name and address that do not change), a **supervisor** that restarts it (systemd, launchd, a container restart policy), a **log** someone can read, and a **health signal** (`$SYS` or an LWT topic) so the rest of the system can tell "quiet" from "dead". A laptop provides none of these reliably: it suspends, it roams, it leaves the room. That is the argument for the Pi in the project, not a preference.

**One framework, not the only one.** IoTempower sits on PlatformIO and replaces the Arduino IDE once there is more than one node; its job is to make the same declaration build every node. The point is the discipline, not the tool — a raw PlatformIO project does the same job with more work, and you should be able to say why you would choose either.

**Declarative does not mean no code.** `setup.cpp` describes **what is attached**, not the boilerplate that keeps Wi-Fi and MQTT alive. The generated runtime supplies reconnects, publishing and the `<node>/<device>` convention. `system.conf` holds the credentials, which is why it stays out of Git.

**Rollout patterns.** **Canary** limits the blast radius to one node; **rolling** updates a few at a time; **all-at-once** is fast with no safety net. A deployment command that returns only means the upload was attempted — **observed behaviour is the proof**. A node that is offline during the rollout is not updated, no matter what the command printed.

**What OTA requires.** A running OTA-capable firmware (from the first flash), reachability, stable power (a brownout mid-upload is how a node ends up half-updated), and a board and identity that match.

**The recovery ladder** — cheapest first: power, link and broker; the node name and the topic it actually publishes; re-deploy the last known-good definition; USB and `deploy serial`; factory reset or bootloader recovery — with the instructor.

**The namespace is the fleet's API.** First segment: node identity. Next: device. `/set`: command direction. A wildcard cannot repair an inconsistent name, and renaming is an API change.

**Reuse.** The same stack installs on [Termux](https://github.com/iotempire/iotempower/blob/master/doc/installation.rst), so an old Android phone can be a node host, and a Raspberry Pi 4 is a lab server. The class's sustainability angle is what you can keep alive, not what you buy.

## 📎 Appendix B — the commands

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

`node.conf` — the board string the instructor confirms:

```text
board="m5stickc plus2"
```

`setup.cpp` — a declaration, not a driver:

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
