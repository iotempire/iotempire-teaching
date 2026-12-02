# Ask the prof - the blackboard hour

> Instructor note for the `## 🧑‍🏫 Ask the prof` section in
> [Module 5](../modules/05-wireless-technologies-and-espnow.md). Students see two
> paragraphs; this page holds the format and the questions I actually ask.

## 1. Why the section exists

The class is an experiment and does not hide it. Three pressures meet in the room:

- **Curriculum modernization.** The module handbook is being reworked while the course runs.
- **AI in education.** The tooling changes faster than a syllabus can follow, and the reflex
  "ask the model" now arrives before the reflex "understand the system".
- **Company expectations.** Graduates are increasingly expected to *drive* AI, not to have
  learned the fundamentals first.

The class answers with the opposite order: build the mental model, then use AI as a tool whose
answers are verified. That is also why some days are rougher than a polished course.

## 2. Format

- **Blackboard, no slides.** 10–30 minutes, usually at the start of the day, sometimes when a
  question breaks out mid-round. The length follows the room: a few good questions can fill ten
  minutes, and a silent room gets the script in §2.1.
- **Draw.** The campus, the NAT, the overlay, the container, the packet path. The drawing is the
  answer; the slides would only hide the uncertainty.
- **Admit ignorance out loud.** "I don't know, let me look it up" is the lesson. The instructor is
  an expert in networks and IoT, not in memorization, and says so.
- **One question minimum per module.** Two or three if the room is warm. Unanswered questions go
  into the students' `## Study log`; that list is the real syllabus.
- **Say the evidence rule once, at the start.** The learning goals are the contract, a convoluted
  task may be negotiated, and unfinished exploration with logs counts. The canonical text is
  [How tasks and evidence work](../modules/00-index.md#how-tasks-and-evidence-work) - one sentence
  out loud, not a speech.
- **No slides also means no script.** The questions below are prompts, not a presentation.

### 2.1 The 30-minute script (when they want to be talked at)

Use this when the room is silent or explicitly asks for a talk. It is a fallback, not the plan: the
first two minutes are still an invitation, and any question interrupts the script. The two slides in
[`02-why-nebula.md`](../slides/02-why-nebula.md) are the projection version of B and D if the board
is not usable.

| Time | Beat | What you do |
|---|---|---|
| 0–4 | **Why this format** | The experiment (curriculum modernization, AI, companies expecting "AI first"), then the deal: *ask me anything; if you don't, I talk and you interrupt.* One sentence on the goal: understand the system, then verify the AI. |
| 4–14 | **Why an overlay at all** | Three columns: campus (one public IPv4, no IPv6, client isolation), home (CGNAT), VPS (the lighthouse). Then the four alternatives that fail - port forward per device, public broker, VPN per student, layer-2 mesh - each with the reason in one sentence. Then the address plan `10.100.0.0/16` and the certificate bound to it. |
| 14–22 | **Draw the architecture with real addresses** | Sensor `192.168.14.x` → router `.1` → WAN → overlay `10.100.0.x` → lighthouse `10.100.0.1` → container `10.88.0.x` → browser. Every arrow is a translation. **Draw one deliberate mistake** (e.g. the container with a `192.168.14.x` address, or the sensor reaching `10.100.x` without the router) and let them find it. Then they draw their own pod's path. |
| 22–28 | **Two hard questions** | *Where does one packet leave the building?* (name every rewrite; one hop is logically different). *Which failure would you never notice?* (one-way firewall rule, stale retained value, wrong ESP-NOW channel, a client that says goodbye). Take answers; park the rest in `## Study log`. |
| 28–30 | **Close** | What I will look up and bring next time; what goes in the log. No summary slide. |

**If the room is warm after B,** stop the script and take questions - the drawing stays on the board
as the shared object. **If they are lost in B,** the four ideas from the Tailscale video are a
three-minute rescue: an encrypted tunnel, a key map, the reply rule, a relay.

## 3. The questions

### Q1 - Why does this class use an overlay at all?

Draw the campus (one public IPv4, no IPv6, client isolation), a home connection (CGNAT), and the
VPS. Then draw `10.100.0.0/16` and ask who owns it. Nothing in the physical network changed; every
node runs a client. Then argue the alternatives: a port forward per device, one public broker, a
VPN per student. Why does each fail at fifteen pods?

### Q2 - Draw your own architecture, with real addresses

Sensor `192.168.14.x` → router `192.168.14.1` → WAN address → overlay `10.100.0.x` → lighthouse
`10.100.0.1` → container `10.88.0.x` → browser. Every arrow is a **translation** and a
**decision**. Draw yours with one deliberate mistake and let the room find it; then they draw
theirs for the pod.

### Q3 - Where does one packet leave the building?

Trace a single temperature value from the chip to the browser. Name every hop, every rewrite, and
the one hop that is logically different from all the others.

### Q4 - Which failure would you never notice?

One-way firewall rule, wrong Wi-Fi channel, MTU, a retained stale value, a client that says
goodbye. Which of these has a symptom, and which has none?

## 4. The Feynman reference

The style is borrowed from **Feynman's own account of the *Lectures on Physics***, which are
openly readable at [feynmanlectures.caltech.edu](https://www.feynmanlectures.caltech.edu/). His
preface ([Vol. I, "Feynman's Preface"](https://www.feynmanlectures.caltech.edu/I_91.html)) is the
part worth reading before the first session:

- *"The whole thing was essentially an experiment."* He treated a lecture course as an experiment,
  not as a delivery format.
- *"There wasn't any feedback from the students to the lecturer to indicate how well the lectures
  were going over. This is indeed a very serious difficulty."* That is the reason this class has an
  explicit question slot instead of a silent lecture.
- *"I don't think I did very well by the students."* The most famous physics teacher of the century
  published his own verdict that the experiment partly failed. A class can admit that and keep
  going.

Take from it: **experiment openly, ask for feedback, and say when something did not work.** Do not
take from it the idea that brilliance excuses a lack of feedback - that is exactly the failure
Feynman names.

The story is also contested, which is useful to mention if a student asks: Caltech's own page
[Popular misconceptions about the *Feynman Lectures*](https://www.feynmanlectures.caltech.edu/info/popular_misconceptions_about_FLP.html)
disputes parts of the recollection about attendance. A good blackboard example of "one source is
not the whole story".

## 5. What not to do

- Do not turn a question-driven hour into a lecture. If the room wants to be talked at, use the
  script in §2.1 and keep it to 30 minutes - the script is the exception, not the default.
- Do not answer every question. Park the ones that need a source, and bring the answer next time -
  that models the verification habit better than a confident answer.
- Do not repeat this section verbatim in every module. For WS 2026/27 it lives in **Module 5
  only**; Module 7 is the candidate if it lands, otherwise it stays a one-off. The questions stay
  in this note, not in the workbook.

## 6. Answers to bring to the room (WS 2026/27)

Two questions, 2026-12-02. If the room is full, draw the diagram instead of talking.

### 6.1 How does the Nebula packet get from the HSBI router to our router in the classroom?

The bundle does not travel - it was handed out and installed. What travels is the encrypted
overlay traffic, and it takes the long way round because the two routers sit behind the same NAT.

- The pod router has a private address on the classroom LAN. The campus has **one public IPv4** and
a NAT.
- Two hosts behind that NAT cannot reach each other through the public address: the NAT would have
to send a packet from inside to its own public address and back in. That is **hairpinning**, and
the campus edge does not do it. eduroam client isolation closes the same shortcut on Wi-Fi.
- So both nodes keep an **outbound** session to the lighthouse (UDP 4242). The NAT creates a
mapping for each. The lighthouse learns both mappings and forwards one peer's packets into the
other's mapping.
- The relay sees the public addresses and the overlay addresses. It **cannot read the payload**:
the nodes encrypt end to end with their certificate keys. That is why a VPS is a fair price - it
carries bytes, not trust.
- Direct connections still happen when the NATs are independent (a pod at home): both sides punch
out, the lighthouse introduces them, and the path becomes direct.

```mermaid
flowchart LR
    subgraph campus["Campus LAN: one public IPv4, NAT without hairpinning"]
        R["Pod router 10.100.0.14"]
        H["Instructor host 10.100.0.3"]
    end
    V["VPS: lighthouse and relay 10.100.0.1"]
    R -.->|direct UDP 4242, dropped| H
    R -->|UDP 4242 out| V
    H -->|UDP 4242 out| V
    V -->|relay, still encrypted| R
    V -->|relay, still encrypted| H
```

Say the path as numbers: `10.100.0.14` -> campus NAT `212.201.138.168:random` -> `10.100.0.1:4242`
-> back down the peer's mapping -> `10.100.0.3`. Two NAT mappings, one relay, two trips to the VPS.

### 6.2 Up to what message frequency is MQTT the right protocol?

Reframe before answering: **frequency alone is not the limit**. Three limits decide - aggregate
broker throughput, the latency and jitter the job needs, and whether you need history or replay.
Fan-out multiplies everything: one message per second to 1000 subscribers is 1000 messages per
second.

Numbers, checked 2026-12-02:

| System | Throughput | Latency | Note |
|---|---|---|---|
| Mosquitto, server CPU | 26k-40k msg/s | p50 2.2 ms at QoS 0, 7.9 ms at QoS 2 | 2026 edge-broker benchmark |
| Mosquitto, vendor benchmark | ~40k point-to-point, ~82k fan-out | rises to seconds at saturation | published by EMQX, a competitor |
| Mosquitto, router CPU | low thousands (estimate) | ms | not measured here - test below |
| Kafka | 100k to millions | 10-100 ms | batching and disk |
| RabbitMQ / AMQP | tens of thousands | ms | richer routing, more overhead |
| OPC UA PubSub / DDS | not the metric | 1-10 ms | for control, not telemetry |

Rules of thumb:

- Up to roughly **1 kHz aggregate** with a tolerance of **10 ms or more**: MQTT is fine, even on the
router.
- **1-10 kHz**: aggregate at the edge, or move the hot path to NATS, ZeroMQ or OPC UA PubSub.
Measure before choosing.
- Above **10k msg/s**, or if you need replay and history: Kafka (or NATS JetStream) behind the
broker.
- Below **10 ms and deterministic**: MQTT over TCP is the wrong tool at any rate - DDS, OPC UA
PubSub over UDP, or EtherCAT for cyclic control.

AMQP is not the throughput answer; it is the same class of broker with richer routing. Kafka is
the volume answer, NATS the low-latency fan-out answer, DDS and EtherCAT the determinism answers.

For our router: one pod is ~5 values at 1 Hz, so ~5 messages/second on its own broker; all 15 pods on one broker would still be ~75/second. That is a rounding error against even a low-thousands broker. The class will never
reach the broker's limit; the 2.4 GHz link and the overlay latency come first. The router also
runs plain 1883 on purpose - TLS on a small CPU is expensive, and the overlay already carries the
traffic.

Thirty-second test on the pod router (start the subscriber first):

```sh
# terminal 1 - subscriber, counts for 20 seconds
timeout 20 mosquitto_sub -h 192.168.14.1 -t bench -q 0 -v | wc -l

# terminal 2 - publisher, one connection, ten thousand messages
time yes x | head -n 10000 | mosquitto_pub -h 192.168.14.1 -t bench -l -q 0
```

Read the seconds from `time` and the count from the subscriber: 10,000 in one second is 10k/s, in
two seconds 5k/s. Repeat with `-q 1` and the number drops - that is what acknowledgements cost.
The measurement includes the laptop, the Wi-Fi and the router, which is the number a student
actually cares about.

**Sources (verified 2026-12-02):** [Benchmarking Message Brokers for IoT Edge Computing](https://arxiv.org/html/2603.21600v1)
(2026) for the Mosquitto server numbers and the QoS latency; [Open MQTT Benchmarking: Mosquitto vs
NanoMQ](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mosquitto-vs-nanomq)
(vendor, read with that bias) for the fan-out figures; [Kafka vs MQTT](https://flowfuse.com/blog/2025/12/kafka-vs-mqtt)
(2025-12) for the Kafka ranges; [OPC Foundation - OPC UA vs MQTT vs AMQP](https://opcconnect.opcfoundation.org/2017/10/should-i-use-opc-ua-mqtt-amqp)
for the 1-10 ms PubSub window.
