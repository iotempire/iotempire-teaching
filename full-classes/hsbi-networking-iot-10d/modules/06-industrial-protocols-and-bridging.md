# Module 6 – Industrial Protocols & Edge Bridging: Modbus, OPC-UA & RS-485 (overview; optional lab)

[← Back to Module 5](./05-wireless-technologies-and-espnow.md) | [Quick module index](./00-index.md) | [Next: Module 7 →](./07-fleet-management-and-iotempower.md)

**Course placement:** Fri 2026-12-11, both slots - a short industrial briefing: start a simulated meter, place the protocols, argue the seam, one RS-485/Modbus demo if the hardware is there, and a simulated bridge. There is no factory and no industrial lab. The second slot is Module 6 studio: finish the bridge, run the EtherCAT capture, or do the homework. There is no kickoff today; it moves to Dec 14 after Module 7.

## 🎯 Learning Goals

1. Place fieldbus protocols (Modbus RTU/TCP, OPC-UA, CAN, EtherCAT, TSN) on the layers and justify one choice per job.
2. Explain determinism: why a motion-control loop cannot run over ordinary Wi-Fi/TCP, and what EtherCAT and TSN change.
3. Explain the wrapper as three translations - register → named field, polling → publish, device → topic - and say what it loses.
4. Build a Modbus → MQTT bridge against a simulated meter.

## 📖 The Challenge - The Meter That Speaks 1979

**Brinkmann Maschinenbau** has a working test rig and a familiar problem: the energy meter speaks Modbus RTU over RS-485, the PLC speaks Modbus TCP, the new monitoring platform speaks MQTT with JSON, and nobody wants to touch the certified PLC code.

Automation engineer **Sofia Roth** needs a non-invasive bridge: read the meter's registers, give them names and units, publish them into the local IoT fabric. She also has to explain why a microsecond motion loop cannot run over ordinary Wi-Fi.

**Done when you can show:** the simulated meter running and three values read · a bus map with one justified choice for the meter and one for the motion axis · one register read (or the register map and what you would read) · a register-to-topic translation and what it loses · the simulated bridge running.

**Constraints.** No PLC changes, no plant data, no hardware dependency. One Modbus video in the briefing, one demo if the adapter is there, one bridge; EtherCAT is an optional stretch with its own video and capture.

## The Briefing

### ★ Task 1 - Start the meter

- Start the simulated meter from [Appendix B](#-appendix-b---the-simulated-bridge) and read its first three values with the two-line client next to it.
- Run it twice; the numbers move. You have just used Modbus TCP without naming it.
- Before the map, skim [Appendix A](#-appendix-a---the-study) and [Appendix B](#-appendix-b---the-simulated-bridge). A is the study - the register model, RS-485, and why ordinary Ethernet is not deterministic. B is the code you just ran. They set the expectation for the slot: you are not building an industrial lab; you are reading a register, arguing a seam, and running a bridge.
- Write the three values and one sentence: what did the client know that you did not?

**Source (verified 2026-11-30):** [pymodbus documentation](https://pymodbus.readthedocs.io/en/latest/) - the client call and the simulator behind Appendix B.

**Discuss:** *"What did you just do that you could not name yet?"*

### ★ Task 2 - Place the protocols

- Fill the map for two jobs: the energy meter (Modbus RTU over RS-485) and a microsecond motion axis.
- One sentence per choice, naming the constraint that decided it.
- Mark the cells you could not verify - that column is worth more than a confident table.

| Protocol | Where it lives | Determinism | Best fit |
|---|---|---|---|
| Modbus RTU | RS-485, application layer, CRC16 | polling; predictable, not hard real-time | meters, retrofits over existing wire |
| Modbus TCP | TCP/502, same PDU as RTU | best-effort | routable register access |
| OPC-UA | TCP/4840 or WebSocket; information model + security | best-effort | semantics and IT/OT integration |
| CAN / CANopen | differential bus, priority arbitration | deterministic enough for control | vehicles, machinery, embedded |
| EtherCAT | Ethernet, frames processed on the fly | cyclic, microseconds | motion control |
| TSN | Ethernet, time-aware shaping | bounded latency | converged IT/OT |
| MQTT | TCP/1883, broker | best-effort; QoS is delivery, not latency | telemetry and integration |

**Source (verified 2026-11-30):** [Modbus Application Protocol V1.1b3](https://modbus.org/file/secure/modbusprotocolspecification.pdf) - the data model (coils, discrete inputs, input/holding registers), the function codes and the RTU/TCP framing. Everything in the first two rows comes from here.

**Discuss:** *"Which layers does Modbus RTU own, and which does Modbus TCP borrow?"*

### ★ Task 3 - Argue the seam

- Watch [RealPars - What is Modbus?](https://www.youtube.com/watch?v=txi2p5_OjKU) - the register model and RTU. One video is enough for the seam; EtherCAT gets its own video and capture in the stretch.
- While watching, hold two questions: (1) What travels on the wire that the video never draws? (2) Who decides the meaning of a bit - the device or the reader?
- Answer in one line each: what does Modbus add on top of RS-485? Where does the wrapper sit?
- Then argue: the PLC team refuses code changes and the IT team wants JSON. What does each side actually own?

**Source (verified 2026-11-30):** [OPC Foundation - OPC UA](https://opcfoundation.org/about/opc-technologies/opc-ua/) - what a *named, typed, timestamped* information model buys over a register table, and the certificate-based security a bare Modbus link does not have.

**Discuss:** *"What does Modbus add on top of RS-485?"*

### ★ Task 4 - Touch the bus

- Wire A, B and GND on the RS-485 adapter; common ground, termination only if the bus needs it.
- Read the values from Task 1 again, now with the register map or the vendor tool in front of you; note the address, the function code, the scaling. The 16-bit word you are reading is a **holding register** - that is the whole name for it.
- Publish it as `factory/meter/power` with `mosquitto_pub`.
- No adapter? Take the register map from the meter datasheet and write down the exact read you would issue.

**Source (verified 2026-11-30):** [pymodbus documentation](https://pymodbus.readthedocs.io/en/latest/) - the client call, the address conventions, and the version changes that break old tutorials (see [Appendix B](#-appendix-b---the-simulated-bridge)).

**Discuss:** *"What does the wrapper add?"*

### ★ Task 5 - Simulate the bridge

- Keep the meter from Task 1 running, then start the bridge: [Appendix B](#-appendix-b---the-simulated-bridge) has both scripts.
- Watch the values appear on `mosquitto_sub -v -t 'factory/#'`.
- Break it once: stop the Modbus server, or publish a negative power value. What does the bridge do, and what should it do?

**Source (verified 2026-11-30):** [Eclipse Paho - Python client](https://eclipse.dev/paho/) - the MQTT client from Module 4; the bridge is that client plus a poll loop.

**Discuss:** *"What is lost in the translation?"*

### ◇ Stretch - EtherCAT: the frame that never stops

No hardware needed. Three steps, then one answer.

1. Watch [RealPars - What is EtherCAT?](https://www.youtube.com/watch?v=tYAl2jkaB8Q) (2019). Same channel as the Modbus video; the argument is one frame that visits every slave in one pass.
2. Download the class capture [ethercat-kickcat.pcap.gz](../instructor-notes/module6-kickcat-lab/ethercat-kickcat.pcap.gz) (108 kB, about 5 s from the KickCAT EasyCAT pair), or the larger [ethercat_example.pcap](https://raw.githubusercontent.com/cisagov/icsnpp-ethercat/main/testing/traces/ethercat_example.pcap) (4.5 MB, 39 s of a real line), or the [ethercat.cap.gz](https://wiki.wireshark.org/samplecaptures#ethercat) boot-up. Open it in Wireshark or `tshark -r`, filter `ecat`, and find the EtherType `0x88A4`, one datagram, and the **working counter**. The class capture carries `LRD`, `LWR`, and `FPRD`; the ICSNPP capture carries five datagrams (`LRD`, `LRW`, `LWR`, `LRD`, `BRD`). There is no IP header, no port, and no socket.
3. Optional live demo: run the verified KickCAT `simulated_bus` recipe in the [instructor note](../instructor-notes/module6-kickcat-lab/README.md). It reaches `OPERATIONAL` and prints `Process data: 11 input byte(s), 11 output byte(s)`. If you want the frames from your own machine, the same note's `capture.sh` runs the two-process simulator and a master on a veth inside `unshare -Urn` and writes a pcap - no sudo on Linux/WSL2. That is how the class capture was made.

Then answer: what does "on the fly" remove that TCP adds, and what does the simulation not prove?

**If you only want the data, stop after step 2.** The class capture is already in the repository; the external captures are alternatives. The KickCAT run is a C++/CMake build (Conan fetches the dependencies), so it needs a compiler, CMake, and Make - not just `uv`. The instructor note has the recipe.

The bus does not travel over the overlay: EtherCAT is Layer 2 (`0x88A4`), the Nebula overlay is Layer 3. That is the seam. You bridge the *data* with a gateway (an EtherCAT master that publishes MQTT or OPC UA), not the bus.

If a guest brings a test device, take the demo and the topology instead of step 3.

**Sources (verified 2026-12-05):** [EtherCAT Technology Group - Technology](https://www.ethercat.org/en/technology.html) - the frame, the topology and the cycle; [ICSNPP EtherCAT example capture](https://raw.githubusercontent.com/cisagov/icsnpp-ethercat/main/testing/traces/ethercat_example.pcap) - 39 s of a real line with five datagrams per frame; [Wireshark sample captures](https://wiki.wireshark.org/samplecaptures#ethercat) - the boot-up trace; [RealPars - What is EtherCAT?](https://www.youtube.com/watch?v=tYAl2jkaB8Q) - the 10-minute explanation; [KickCAT](https://github.com/leducp/KickCAT) - the open stack behind the simulated slave.

## 🤖 Ask an LLM - then verify

- "Contrast a Modbus holding register, an OPC-UA variable node and an MQTT topic. What is gained and lost in each translation?"
- "Why is standard Ethernet non-deterministic, and what does TSN change for a motion loop?"
- "Design a read-only Modbus-to-MQTT bridge for a power meter: polling, timeouts, scaling, units, and what to do when the PLC is unreachable."

Wrong or vague answers go into `## Study log`.

## 🔁 Curiosities

No ritual. Note the odd bits as you go - a register that was signed and read as 65,000, a CRC error that looked like a dead device, a unit missing from the map - and say them out loud at the break or in `## Study log`.

## ✅ Evidence

One paragraph plus artefacts: the meter and the first three values · the bus map with two justified choices · one register read (or the read you would issue) · the register-to-topic translation with what it loses · the bridge scripts and the MQTT stream.

## 📚 Resources

One verified primary source per task, checked 2026-11-30; the EtherCAT sources were checked 2026-12-05, and the live capture was verified 2026-12-10.

- [Modbus Application Protocol V1.1b3](https://modbus.org/file/secure/modbusprotocolspecification.pdf) - the specification (Task 2).
- [OPC Foundation - OPC UA](https://opcfoundation.org/about/opc-technologies/opc-ua/) - the information model (Task 3).
- [pymodbus](https://pymodbus.readthedocs.io/en/latest/) - the Python client and simulator (Tasks 1 and 4).
- [Eclipse Paho - Python client](https://eclipse.dev/paho/) - the MQTT client (Task 5).
- [EtherCAT Technology Group - Technology](https://www.ethercat.org/en/technology.html) - the frame, the topology, the cycle (stretch).
- [RealPars - What is EtherCAT?](https://www.youtube.com/watch?v=tYAl2jkaB8Q) - the 10-minute explanation (stretch).
- [Class capture](../instructor-notes/module6-kickcat-lab/ethercat-kickcat.pcap.gz) - 5 s from the KickCAT EasyCAT pair, generated 2026-12-10 (stretch).
- [KickCAT live capture recipe](../instructor-notes/module6-kickcat-lab/README.md#10-live-capture-without-root-linuxwsl2) - the rootless `unshare` script (stretch).
- [ICSNPP EtherCAT example capture](https://raw.githubusercontent.com/cisagov/icsnpp-ethercat/main/testing/traces/ethercat_example.pcap) - 39 s of a real line, five datagrams per frame (stretch).
- [Wireshark sample captures](https://wiki.wireshark.org/samplecaptures#ethercat) - the smaller Beckhoff boot-up trace, `ethercat.cap.gz` (stretch).
- [KickCAT](https://github.com/leducp/KickCAT) - the open EtherCAT stack; `simulated_bus` is the slave without hardware (stretch).
- The [resource bank](./Z-resources-bank.md) - OPC-UA quick nodes, MQTT cheat sheet.

---

## 📎 Appendix A - the study

Read when a task makes you want it.

**Modbus (1979).** An application-layer protocol at OSI layer 7: master/slave (client/server) polling over a register-based data model - coils and discrete inputs are bits, input and holding registers are 16-bit words. **Modbus RTU** runs over RS-485 with a CRC16 and a slave address; **Modbus TCP** keeps the same PDU and wraps it in TCP/502 with a transaction ID. A register has no name, unit, timestamp or quality - that is the gap every wrapper fills.

**RS-485.** A differential, multi-drop physical layer: two signal wires plus a common ground, a shared bus, one driver speaking at a time (half-duplex). It is robust over long runs and cheap, which is why it survived from the 1980s into meters and PLCs. Modbus adds framing and addressing on top; it does not add speed, security or semantics.

**OPC-UA.** Replaces the register table with an object-oriented information model: typed nodes, engineering units, timestamps, access levels, and certificate-based security over TCP/4840 (or WebSockets). It lives in the upper layers and treats the lower ones as transport. The price is complexity: a companion specification, a server, a certificate exchange.

**Why ordinary Ethernet is not deterministic.** Frames queue in switches, TCP retransmits, and CSMA/CA lets stations wait for a free slot. The delay is *bounded but unknown*, which is fine for telemetry and fatal for a control loop that must close every 250 µs. Two answers: **EtherCAT** (the master sends one frame that each slave reads and writes as it passes - the cycle is bounded by the wire) and **TSN** (IEEE 802.1 time-aware shaping, scheduling critical traffic on otherwise standard Ethernet).

**CANopen and CoE.** CANopen defines an object dictionary, PDOs (cyclic process data) and SDOs (parameter access) over CAN. EtherCAT's CoE is *the same object dictionary over EtherCAT* - which is why "fieldbus" is a family of ideas, not a list of plugs.

**The wrapper in three translations.** Register → named field (names, units, scaling from the register map); polling → publish (the master asks, the MQTT client announces); device → topic (the topic carries location and measurement). What is lost: the device's own semantics, its timing guarantees, its error model. A wrapper is a product decision, not a line of code.

## 📎 Appendix B - the simulated bridge

Two files in a `uv` environment (`uv add pymodbus paho-mqtt`). The labels are the lesson: the server pretends to be a meter, the bridge is the seam.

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

**Read it** - the two-line client for Task 1:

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
mqttc.connect("192.168.14.1", 1883)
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

**The version trap.** pymodbus renames things across the 3.x line: `ModbusSlaveContext`/`slaves=` became `ModbusDeviceContext`/`devices=`, and the unit argument moved from `unit` to `slave` to `device_id`. paho-mqtt 2.x requires the `CallbackAPIVersion`. If a call fails, the version's own docs are the source - updating one keyword is the whole job, and that is what "maintaining a bridge" means.
