# Module 6 – Industrial Protocols & Edge Bridging: Modbus, OPC-UA & RS-485 (overview; optional lab)

[← Back to Module 5](./05-wireless-technologies-and-espnow.md) | [Quick module index](./00-index.md) | [Next: Module 7 →](./07-fleet-management-and-iotempower.md)

**Course placement:** Fri 2026-12-11, both slots. No briefing: the slot opens with a role jigsaw, then a simulated meter, a protocol map you keep correcting, one RS-485/Modbus demo if the hardware is there, and a simulated bridge. There is no factory and no industrial lab. The second slot is Module 6 studio: finish the bridge, run the EtherCAT capture, or do the homework. There is no kickoff today; it moves to Dec 14 after Module 7.

## 🎯 Learning Goals

1. Place fieldbus protocols (Modbus RTU/TCP, OPC-UA, CAN, EtherCAT, TSN) on the layers and justify one choice per job from the constraint that actually decides it - cost, determinism, service life or liability.
2. Explain determinism: why a motion-control loop cannot run over ordinary Wi-Fi/TCP, and what EtherCAT and TSN change.
3. Explain the wrapper as three translations - register → named field, polling → publish, device → topic - and say what it loses.
4. Build a Modbus → MQTT bridge against a simulated meter.

## 📖 The Challenge - The Meter That Speaks 1979

**Brinkmann Maschinenbau** has a working test rig and a familiar problem: the energy meter speaks Modbus RTU over RS-485, the PLC speaks Modbus TCP, the new monitoring platform speaks MQTT with JSON, and nobody wants to touch the certified PLC code.

Automation engineer **Sofia Roth** needs a non-invasive bridge: read the meter's registers, give them names and units, publish them into the local IoT fabric. She also has to explain why a microsecond motion loop cannot run over ordinary Wi-Fi.

Two streets away, **Röstwerk Gütersloh** is automating the same kind of machine with three engineers, four months of runway and a bill of materials that decides whether the next batch ships. Both companies buy the same parts and answer the same questions differently - and that disagreement is where this module starts.

**Done when you can show:** the simulated meter running and three values read · a protocol map that started as guesses, with the `?` cells you could not close named out loud · one register read (or the register map and what you would read) · a register-to-topic translation and what it loses · the simulated bridge running.

**Constraints.** No PLC changes, no plant data, no hardware dependency for the main tasks. One Modbus video in the slot, one demo if an adapter is free (two or three adapters in the room, so it is a queue, not a per-pod requirement), one bridge. Two optional stretches: the 7-in-one Modbus soil probe and its video - watching alone needs no hardware, so a single student can take half of it - for a pod that finishes early, and EtherCAT with its own video and capture.

## The Build - **Challenging**

### ★ Task 1 - Two factories, one decision

A jigsaw. You argue from a role, not from your own opinion, and you write down what you cannot yet prove. Being right is not the point: the wrong cells are the questions the rest of the module answers.

**Do not open Appendix A yet.** It answers most of the cells below, which is exactly why it waits until Task 2. The guess is the only part of this slot that nobody can do for you.

**Split the roles in your Task Pod.** In a pod of three, one role gets two voices.

- **Role A - Röstwerk Gütersloh**, the automated coffee-roasting micro-factory. Meike Brandt engineers the line with two colleagues, on four months of runway, a BOM (Bill of materials) that decides whether the next batch ships, ESP32s and one Linux box on the floor, and a customer who wants the roast curve in a cloud dashboard.
- **Role B - Brinkmann Maschinenbau**, Sofia Roth's employer. A €1.5M special-purpose line, 16 servo axes that must stay in step, 20 years of spare parts, EMC in a welding hall, and a liability question if a blade stops late.

**First move (5-10 min) - decide alone.** From this menu, pick one protocol per job and write the reason in one line. Do not search, do not read ahead: decide from what you already know.

- Job 1: log temperature and power every 5 s for a dashboard.
- Job 2: emergency-stop a blade and keep two conveyor axes in step.

The menu: Wi-Fi + MQTT · TCP/IP + JSON · RS-485 + Modbus · CAN / EtherCAT · OPC-UA.

**Second move (10-15 min) - attack across the table.** Role A attacks Role B on cloud and IT integration, on toolchain licensing, and on how hard that stack is to hire for. Role B attacks Role A on electrical noise in a welding hall, on OS scheduling jitter under load, and on what determinism means when a person stands next to the blade. Attack the argument, not the person, and note the strongest point you hear against your own choice.

**Debrief (5-10 min) - fill the map below with your guesses.** Fill what you can, put `?` in every cell you cannot verify yet, and leave the cell empty if you have no idea. The `?` cells are the work of the rest of the module; by the end of Task 4 (or Task 5, if you take an adapter) most of them should be gone, and the ones still standing belong in your evidence.

| Protocol | Where it lives | Determinism | Best fit |
|---|---|---|---|
| Modbus RTU |  |  |  |
| Modbus TCP |  |  |  |
| OPC-UA |  |  |  |
| CAN / CANopen |  |  |  |
| EtherCAT |  |  |  |
| TSN |  |  |  |
| MQTT |  |  |  |

The two jobs will not get the same answer, and that is the lesson: one protocol for both is the answer of somebody who has not been inside a factory.

**Source (verified 2026-12-11):** [Modbus specifications](https://www.modbus.org/specs.php) - the Application Protocol V1.1b3 (data model: coils, discrete inputs, input and holding registers; function codes; RTU/TCP framing). Open it when a `?` cell needs it, not before.

**Discuss:** *"Which constraint decided your job-2 choice - and which one would have decided it for the other company?"*

*Hint: Role B's noise argument is not folklore. "Why a differential pair shrugs off noise" in [Appendix A](#-appendix-a---the-study) has the mechanism, if you want it while the `?` cells are still open.*

### ★ Task 2 - Start the meter

- Start the simulated meter from [Appendix B](#-appendix-b---the-simulated-bridge) and read its first three values with the two-line client next to it.
- Run it twice; the numbers move. You have just used Modbus TCP without naming it.
- Now read [Appendix A](#-appendix-a---the-study) and [Appendix B](#-appendix-b---the-simulated-bridge) against the map from Task 1. A is the study - the register model, RS-485, and why ordinary Ethernet is not deterministic; B is the code you just ran. After each paragraph, fix one cell and note the line you replaced. The appendix ends with the same map filled in; compare it there rather than at the start, so your guesses stay yours long enough to be tested.
- Write the three values and one sentence: what did the client know that you did not?

**Source (verified 2026-12-11):** [pymodbus documentation](https://pymodbus.readthedocs.io/en/latest/) - the client call and the simulator behind Appendix B.

**Discuss:** *"What did you just do that you could not name yet?"*

### ★ Task 3 - Argue the seam

- Watch [RealPars - What is Modbus and How does it Work?](https://www.youtube.com/watch?v=txi2p5_OjKU) (2018) - the register model and RTU. Watch it together or alone with headphones and auto-subtitles; take keywords while it runs, then answer immediately:
  1. What travels on the wire that the video never draws?
  2. Who decides the meaning of a bit - the device or the reader?
- Then answer in one line each: what does Modbus add on top of RS-485? Where does the wrapper sit? Every answer that settles a cell in Task 1's map goes into the map.
- Argue: the PLC team refuses code changes and the IT team wants JSON. What does each side actually own?

**Source (verified 2026-12-11):** [OPC Foundation - OPC Unified Architecture](https://opcfoundation.org/about/opc-technologies/opc-ua) - what a *named, typed, timestamped* information model buys over a register table, and the certificate-based security a bare Modbus link does not have.

**Discuss:** *"What does Modbus add on top of RS-485?"*

### ★ Task 4 - Simulate the bridge

- Keep the meter from Task 2 running, then start the bridge: [Appendix B](#-appendix-b---the-simulated-bridge) has both scripts.
- This is the same seam the RealPars video drew in Task 3, now in your own Python: which three translations happen in `bridge.py`, and which one of them is a product decision rather than a line of code?
- Watch the values appear on `mosquitto_sub -v -t 'factory/#'`.
- Break it once: stop the Modbus server, or publish a negative power value. What does the bridge do, and what should it do?

**Source (verified 2026-12-11):** [Eclipse Paho - Python client](https://eclipse.dev/paho/clients/python) - the MQTT client from Module 4 (2.x needs `CallbackAPIVersion.VERSION2`); the bridge is that client plus a poll loop.

**Discuss:** *"What is lost in the translation?"*

### ◇ Task 5 - Touch the bus

Optional, and a queue: the room has two or three adapters in total. Do it if one is free, or if you want the physical proof of what you just bridged. The paper version in the first bullet is worth doing either way - it is the same read the bridge issues.

- **The read on paper.** Take the register map from the meter's datasheet and write down the exact read you would issue: slave address, function code, start register, count, scaling. That sheet is the task; the wire is the bonus.
- **If an adapter is free at your table** (ask the instructor, do not take it from another pod): wire A, B and GND, common ground, termination only if the bus needs it, then read the values from Task 2 again. Note the address, the function code and the scaling. The 16-bit word you are reading is a **holding register** - that is the whole name for it.
- **Publish it** as `factory/meter/power` with `mosquitto_pub`, from the datasheet read or from the live adapter - the publishing step is the same either way.

**Source (verified 2026-12-11):** [pymodbus documentation](https://pymodbus.readthedocs.io/en/latest/) - the client call, the address conventions, and the version changes that break old tutorials (see [Appendix B](#-appendix-b---the-simulated-bridge)).

**Discuss:** *"What does the wrapper add?"*

### ◇ Stretch - The 7-in-one probe on a real bus

Optional, and **nobody screens this for the room** - you watch it on your own if you take it. Half of the stretch needs no hardware at all: the video and its two questions count on their own. The other half needs the one probe in the class box.

**The video, on your own, with headphones and auto-subtitles.** [Andreas Spiess - (502) New (better) Soil Moisture Sensors and RS485 Modbus on ESP32 Arduino](https://www.youtube.com/watch?v=tDR09WTAcpA) (2025; about 19 minutes, 15 at 1.25x). It is mainly about *this family of sensor* - what the cheap ones get wrong, two RS-485 adapters, an Arduino sketch, an ESPHome variant - so read it as the RS-485 and Modbus case study it also is, not as a Modbus tutorial. Take keywords while it runs, then answer:

1. He moves from "some of the common sensors are bad" to a bus with addresses, scaling and a long cable. Which of the old problems does RS-485 fix, and which ones does it leave untouched?
2. Where does his build switch from Modbus registers to MQTT messages, and which two things did he have to lift from the sensor's datasheet to cross that seam?

Then write down the register map and the units you would need if the probe arrived tomorrow. That is the half stretch, and it is enough to count as evidence.

**If the probe is on your bench** - one unit, so one pod or two pods sharing it - keep going, and wire only after the two answers above:

1. Wire A, B, GND and the supply to the adapter. Read the probe's label before you power it - these probes want 5-24 V, not 3.3 V.
2. Write down, before you send anything: slave address, function code, start register, count, baud rate and frame. Then read. Which of those six came from the datasheet, and which did you have to guess? That gap is the seam question 2 asked about.
3. Publish all seven values to `factory/soil/<yourpod>/<quantity>`, one topic per quantity, with the unit in the payload - the same seam as `bridge.py`, seven times.
4. Test one number against physics: probe in air, then in water, then in wet soil. Which value moves, which one barely does, and which one is not a measurement at all?
5. Write the honest paragraph: what would you have to add before this probe goes into a greenhouse that pays for its water?

**Why this probe is the good exercise.** Its pH and NPK numbers are the ones professionals distrust most - they are derived from conductivity, not measured - and the datasheet will not say so. Comparing a number with the physics is the point of the whole class, and it is easier to see on a probe that answers confidently and wrongly.

### ◇ Stretch - EtherCAT: the frame that never stops

No hardware needed. One short animation, one capture, one answer - and an analogy that does most of the work.

1. Watch [EtherCAT Functional Principle (2D)](https://www.youtube.com/watch?v=z2OagcHG-UU) (Beckhoff / EtherCAT Technology Group; the 2D animation the ETG's own implementation guides cite). Watch it together or alone - it is a short animation, so pause it whenever a word goes by too fast. Take keywords for the parts that go by quickly - frame, datagram, slave, working counter - then answer immediately:
   1. How does one frame update many slaves without stopping at any of them?
   2. What does the working counter prove, and what does a counter that never changes tell you?
2. Download the class capture [ethercat-kickcat.pcap.gz](../instructor-notes/module6-kickcat-lab/ethercat-kickcat.pcap.gz) (108 kB, about 5 s from the KickCAT EasyCAT pair), or the larger [ethercat_example.pcap](https://raw.githubusercontent.com/cisagov/icsnpp-ethercat/main/tests/traces/ethercat_example.pcap) (4.5 MB, 39 s of a real line), or the [ethercat.cap.gz](https://wiki.wireshark.org/Protocols/ethercat) boot-up. Open it in Wireshark or `tshark -r`, filter `ecat`, and find the EtherType `0x88A4`, one datagram, and the **working counter**. The class capture carries `LRD`, `LWR`, and `FPRD`; the ICSNPP capture carries five datagrams (`LRD`, `LRW`, `LWR`, `LRD`, `BRD`). There is no IP header, no port, and no socket.
3. Optional live demo: run the verified KickCAT `simulated_bus` recipe in the [instructor note](../instructor-notes/module6-kickcat-lab/README.md). It reaches `OPERATIONAL` and prints `Process data: 11 input byte(s), 11 output byte(s)`. If you want the frames from your own machine, the same note's `capture.sh` runs the two-process simulator and a master on a veth inside `unshare -Urn` and writes a pcap - no sudo on Linux/WSL2. That is how the class capture was made.

Then answer: what does "on the fly" remove that TCP adds, and what does the simulation not prove?

**The analogy to test your answer against.** EtherCAT behaves like a shift register stretched over an Ethernet cable - the same idea as the one behind SPI or I2C. A bit stream moves through every device in a single pass; each device takes its slice out of the stream as it goes past and puts its own slice back in. Nobody receives a frame, nobody rebuilds it, and no software decides "this one is for me". Your two neighbours in this module are the opposite ends. RS-485 Modbus is half-duplex polling: one device speaks, the master waits for the answer, then the next device speaks. TCP/IP sockets go the other way: every node terminates the frame, runs a stack, and schedules a task - which is exactly where the microseconds and the jitter come from. If the shift-register picture feels too simple, that is the point to argue about: what is still software in an EtherCAT slave, and what is the EtherCAT master?

**If you only want the data, stop after step 2.** The class capture is already in the repository; the external captures are alternatives. The KickCAT run is a C++/CMake build (Conan fetches the dependencies), so it needs a compiler, CMake, and Make - not just `uv`. The instructor note has the recipe.

The bus does not travel over the overlay: EtherCAT is Layer 2 (`0x88A4`), the Nebula overlay is Layer 3. That is the seam. You bridge the *data* with a gateway (an EtherCAT master that publishes MQTT or OPC UA), not the bus.

If a guest brings a test device, take the demo and the topology instead of step 3.

**Sources (verified 2026-12-11):** [EtherCAT Technology Group - Technology](https://www.ethercat.org/en/technology.html) - the frame, the topology and the cycle; [ICSNPP EtherCAT example capture](https://raw.githubusercontent.com/cisagov/icsnpp-ethercat/main/tests/traces/ethercat_example.pcap) - 39 s of a real line with five datagrams per frame; [Wireshark - EtherCAT protocol page](https://wiki.wireshark.org/Protocols/ethercat) - the boot-up trace; [EtherCAT Functional Principle (2D)](https://www.youtube.com/watch?v=z2OagcHG-UU) - the animation the ETG cites; [RealPars - What is EtherCAT?](https://www.youtube.com/watch?v=tYAl2jkaB8Q) - the narrated version; [KickCAT](https://github.com/leducp/KickCAT) - the open stack behind the simulated slave.

### ◇ Stretch - Open floor: any sensor, your idea

If the bridge is finished and there is time and hardware left, the module stops being about protocols and becomes about a thing you want to work.

- **The ready path:** [Module 5, Task 6](./05-wireless-technologies-and-espnow.md#-task-6-stretcher---a-real-sensor-on-the-grove-port) already takes one sensor onto MQTT - a DS18B20 on the Grove port, sketch included. Anything from that lab runs here unchanged, because it is the same broker and the same topic idea.
- **The open path:** take a sensor or an actuator out of the box and give it a topic. A smart lock is a good shape: an RFID/NFC reader publishes a tag id, Node-RED decides on a command topic, a servo or a solenoid locks or unlocks, and the lock publishes its state back so the dashboard does not lie. No reader in the box? The same shape works with a keypad, a button, or the phone's NFC through the browser.
- **Why it belongs here:** this is the seam of Task 4 with a real device at the other end, and the reason MQTT is worth the trouble - the device and the logic do not have to know about each other.

Log the topic tree you invented, one payload, what happens when the broker restarts, and how long the unlock takes from tag to motor. That last number is the one a stakeholder asks about.

## 🤖 Ask an LLM - then verify

- "Contrast a Modbus holding register, an OPC-UA variable node and an MQTT topic. What is gained and lost in each translation?"
- "Why is standard Ethernet non-deterministic, and what does TSN change for a motion loop?"
- "Design a read-only Modbus-to-MQTT bridge for a power meter: polling, timeouts, scaling, units, and what to do when the PLC is unreachable."

Wrong or vague answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Note the odd bits as you go - a register that was signed and read as 65,000, a CRC error that looked like a dead device, a unit missing from the map - and say them out loud at the break or in `## Study log`.

## ✅ Evidence

One paragraph plus artefacts: the meter and the first three values · the protocol map from Task 1, with the `?` cells you closed and the ones you could not, and the line that changed your mind · one register read (or the read you would issue) · the register-to-topic translation with what it loses · the bridge scripts and the MQTT stream · if you took the probe stretch, its seven topics and the honest paragraph.

## 📚 Resources

One verified primary source per task. Every link was re-checked 2026-12-11 except the EtherCAT Technology Group page (2026-12-05) and KickCAT (built and captured 2026-12-10).

- [Modbus specifications](https://www.modbus.org/specs.php) - Application Protocol V1.1b3 and the serial/TCP companions (Task 1).
- [OPC Foundation - OPC Unified Architecture](https://opcfoundation.org/about/opc-technologies/opc-ua) - the information model and certificate security (Task 3).
- [pymodbus](https://pymodbus.readthedocs.io/en/latest/) - the Python client and simulator (Tasks 2 and 5).
- [Eclipse Paho - Python client](https://eclipse.dev/paho/clients/python) - the MQTT client (Task 4).
- [RealPars - What is Modbus and How does it Work?](https://www.youtube.com/watch?v=txi2p5_OjKU) (2018) - the seam video (Task 3).
- [Andreas Spiess - (502) New (better) Soil Moisture Sensors and RS485 Modbus on ESP32 Arduino](https://www.youtube.com/watch?v=tDR09WTAcpA) (2025) - the maker-to-industrial break; optional self-study, and the video half of the probe stretch needs no hardware.
- [EtherCAT Functional Principle (2D)](https://www.youtube.com/watch?v=z2OagcHG-UU) - the animation the ETG's own implementation guides cite (stretch).
- [RealPars - What is EtherCAT?](https://www.youtube.com/watch?v=tYAl2jkaB8Q) (2019) - the narrated version of the same argument (stretch).
- [EtherCAT Technology Group - Technology](https://www.ethercat.org/en/technology.html) - the frame, the topology, the cycle (stretch).
- [Class capture](../instructor-notes/module6-kickcat-lab/ethercat-kickcat.pcap.gz) - 5 s from the KickCAT EasyCAT pair (stretch).
- [KickCAT live capture recipe](../instructor-notes/module6-kickcat-lab/README.md#10-live-capture-without-root-linuxwsl2) - the rootless `unshare` script (stretch).
- [ICSNPP EtherCAT example capture](https://raw.githubusercontent.com/cisagov/icsnpp-ethercat/main/tests/traces/ethercat_example.pcap) - 39 s of a real line, five datagrams per frame (stretch).
- [Wireshark - EtherCAT protocol page](https://wiki.wireshark.org/Protocols/ethercat) - the smaller Beckhoff boot-up trace, `ethercat.cap.gz` (stretch).
- [KickCAT](https://github.com/leducp/KickCAT) - the open EtherCAT stack; `simulated_bus` is the slave without hardware (stretch).
- The [resource bank](./Z-resources-bank.md) - OPC-UA quick nodes, the MQTT cheat sheet, and the primer on how ROS 2 drives CAN and EtherCAT motors.

---

## 📎 Appendix A - the study

Read when a task makes you want it.

**Modbus (1979).** An application-layer protocol at OSI layer 7: master/slave (client/server) polling over a register-based data model - coils and discrete inputs are bits, input and holding registers are 16-bit words. **Modbus RTU** runs over RS-485 with a CRC16 and a slave address; **Modbus TCP** keeps the same PDU and wraps it in TCP/502 with a transaction ID. A register has no name, unit, timestamp or quality - that is the gap every wrapper fills.

**RS-485.** A differential, multi-drop physical layer: two signal wires plus a common ground, a shared bus, one driver speaking at a time (half-duplex). It is robust over long runs and cheap, which is why it survived from the 1980s into meters and PLCs. Modbus adds framing and addressing on top; it does not add speed, security or semantics.

**Why a differential pair shrugs off noise.** A single-ended wire is measured against ground, so anything the cable picks up - a welding strike, a contactor, a motor cable running alongside - arrives as part of the reading, and the receiver cannot tell it from signal. RS-485 sends the signal twice: `A` carries it, `B` carries its inverse, and the receiver reads only the difference. Electromagnetic interference (EMI) couples into the pair almost equally on both wires, so it is *common* to both and cancels in the subtraction. Twisting is what makes the two wires share one antenna: it keeps the loop area small and forces the induced voltage to be nearly the same on both - which is also why `A` and `B` have to stay one pair. Split them across two cables and the noise gets two antennas and the receiver has nothing left to cancel. The difference is not a licence to ignore the reference, though: RS-485 transceivers tolerate only a limited common-mode range (roughly -7 V to +12 V), so a large ground potential between two cabinets can push a perfectly healthy differential signal out of that window. That is what "common ground" in the wiring table is for - and it is why Role B in Task 1 opens with the welding hall while Role A opens with the dashboard.

**OPC-UA.** Replaces the register table with an object-oriented information model: typed nodes, engineering units, timestamps, access levels, and certificate-based security over TCP/4840 (or WebSockets). It lives in the upper layers and treats the lower ones as transport. The price is complexity: a companion specification, a server, a certificate exchange.

**Why ordinary Ethernet is not deterministic.** Frames queue in switches, TCP retransmits, and CSMA/CA lets stations wait for a free slot. The delay is *bounded but unknown*, which is fine for telemetry and fatal for a control loop that must close every 250 µs. Two answers: **EtherCAT** (the master sends one frame that each slave reads and writes as it passes - the cycle is bounded by the wire) and **TSN** (IEEE 802.1 time-aware shaping, scheduling critical traffic on otherwise standard Ethernet).

**CANopen and CoE.** CANopen defines an object dictionary, PDOs (cyclic process data) and SDOs (parameter access) over CAN. EtherCAT's CoE is *the same object dictionary over EtherCAT* - which is why "fieldbus" is a family of ideas, not a list of plugs.

**The wrapper in three translations.** Register → named field (names, units, scaling from the register map); polling → publish (the master asks, the MQTT client announces); device → topic (the topic carries location and measurement). What is lost: the device's own semantics, its timing guarantees, its error model. A wrapper is a product decision, not a line of code.

**The same map, filled in.** Compare this with the map from Task 1 after the tasks, not before. Every cell that differs is either a question you can now answer or a mistake worth finding; a cell you would still leave empty is an honest boundary of this overview.

| Protocol | Where it lives | Determinism | Best fit |
|---|---|---|---|
| Modbus RTU | RS-485, application layer, CRC16 | polling; predictable, not hard real-time | meters, retrofits over existing wire |
| Modbus TCP | TCP/502, same PDU as RTU | best-effort | routable register access |
| OPC-UA | TCP/4840 or WebSocket; information model + security | best-effort | semantics and IT/OT integration |
| CAN / CANopen | differential bus, priority arbitration | deterministic enough for control | vehicles, machinery, embedded |
| EtherCAT | Ethernet, frames processed on the fly | cyclic, microseconds | motion control |
| TSN | Ethernet, time-aware shaping | bounded latency | converged IT/OT |
| MQTT | TCP/1883, broker | best-effort; QoS is delivery, not latency | telemetry and integration |

## 📎 Appendix B - the simulated bridge

Two files in a `uv` environment: `uv add "pymodbus<3.10" paho-mqtt`. The labels are the lesson: the server pretends to be a meter, the bridge is the seam.

The three snippets use two different addresses on purpose: the meter binds `0.0.0.0:5020` and both the two-line client and the bridge read it back on `localhost:5020`, so meter, client and bridge run on the same machine; the bridge then publishes to `192.168.14.1:1883`, the Mosquitto that Module 2 installed on the pod router. Neither address is a Nebula address - the overlay is not involved in this module. If your broker runs on the same machine as the bridge, change `192.168.14.1` to `localhost`.

**Simulated meter** - `industrial_meter.py`:

```python
import random, threading, time
from pymodbus.datastore import ModbusSequentialDataBlock, ModbusSlaveContext, ModbusServerContext
from pymodbus.server import StartTcpServer

store = ModbusSlaveContext(hr=ModbusSequentialDataBlock(0, [230, 15, 3450] + [0] * 7))
context = ModbusServerContext(slaves=store, single=True)

def update():
    while True:
        time.sleep(1)
        voltage = int(230 + random.uniform(-3, 3))
        current = int(15 + random.uniform(-1, 2))
        store.setValues(3, 0, [voltage, current, voltage * current])

threading.Thread(target=update, daemon=True).start()
print("meter on 0.0.0.0:5020")
StartTcpServer(context=context, address=("0.0.0.0", 5020))
```

**Read it** - the two-line client for Task 2:

```python
from pymodbus.client import ModbusTcpClient
c = ModbusTcpClient("localhost", port=5020); c.connect()
print(c.read_holding_registers(0, count=3, slave=1).registers)
```

**Bridge** - `bridge.py`:

```python
import json, time
import paho.mqtt.client as mqtt
from pymodbus.client import ModbusTcpClient

mqttc = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
mqttc.connect("192.168.14.1", 1883)   # pod router's Mosquitto; use "localhost" if it runs here
modbus = ModbusTcpClient("localhost", port=5020)
modbus.connect()

while True:
    rr = modbus.read_holding_registers(0, count=3, slave=1)
    if not rr.isError():
        msg = {"voltage_v": rr.registers[0], "current_a": rr.registers[1],
               "power_w": rr.registers[2], "ts": time.time()}
        mqttc.publish("factory/meter/power", json.dumps(msg), qos=1)
        print("published", msg)
    time.sleep(2)
```

**The version trap.** pymodbus renames things across releases: 3.10 replaced `ModbusSlaveContext` with `ModbusDeviceContext`, and `slave=`/`slaves=` with `device_id=`/`device_ids=`; the unit argument had already moved once before. This run pins `pymodbus<3.10` so the snippets above match what you installed - an unpinned install returns the new names and raises `TypeError` on the first call. paho-mqtt 2.x requires the `CallbackAPIVersion`. If a call fails, the version's own docs are the source: pinning it, or updating one keyword, is the whole job, and that is what "maintaining a bridge" means.
