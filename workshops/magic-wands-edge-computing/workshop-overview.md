# Workshop Overview: Magic Wands – Voice and Gesture on the Edge

[← Back to Workbook (README.md)](./README.md) | [Instructor Guide →](./INSTRUCTOR-GUIDE.md)

This document describes the concept, learning outcomes, hardware, and delivery
formats for the **Magic Wands** workshop. It runs as a portable demo for
fairs, student-recruiting events, in-class sessions, or another celebration
with an educational focus. A full spatial-computing and edge-AI workshop is a
later extension and remains in draft.

## 1. Concept and purpose

A wand that reacts to speech and motion is a compact example of an **edge
pipeline**:

```
microphone + IMU  →  Wi-Fi / MQTT  →  local speech-to-text  →  fusion  →  effect
```

The workshop makes that pipeline visible. Participants see a spoken phrase and
a gesture become a physical reaction in the room, then look inside the pieces:
the firmware, the MQTT topics, the Whisper transcript, and the Node-RED flow
that combines them.

The demo uses five wands:

- **wand 01** is the full experience: gesture and microphone.
- **wand 03** mirrors the gesture string on the dashboard.
- **wand 02, 04, 05** stream raw motion data for the live charts.

Only one wand speaks. The other wands demonstrate that the *gestures* can be
taught to anyone – a light joke about magic as a learnable skill, and a useful
way to let the audience participate without five simultaneous speech streams.

## 2. Didactical approach

- **Hardware first, no installation on stage.** The wands are flashed and the
  demo laptop is prepared before the session. The audience only needs a
  browser to see the dashboard.
- **Effect before mechanism.** Cast a spell first; explain the MQTT topic, the
  Whisper step, and the gesture buffer when someone asks how it works.
- **One visible pipeline.** The dashboard shows the raw motion, the gesture
  string, the transcript, and the detected spell. Every stage is observable.
- **Audience participation.** A longer group gesture can close the session;
  the instructor decides whether to use it.
- **Open end.** The spell table is data, not code: adding words, a gesture, or
  a video is a small, safe change.

## 3. Learning outcomes

By the end of the session, participants can:

- explain the stages of a local edge pipeline from sensor to effect and name
  where latency and privacy are decided;
- read an MQTT topic hierarchy (`wandNN/device/subtopic`) and trace a message
  from a stick to a Node-RED node;
- describe how a local speech-to-text model turns microphone chunks into a
  transcript, and why the audio does not need a cloud service;
- explain how continuous IMU data is reduced to a short gesture string and how
  a buffer plus edit distance makes recognition tolerant;
- build or modify a small Node-RED fusion: spoken words AND a gesture pattern
  trigger one action;
- measure the end-to-end lag and identify which stage dominates.

For a longer lab, add: collect a small gesture dataset, compare thresholds,
and write a short measurement note.

## 4. Hardware and software

| Item | Quantity | Purpose |
|---|---|---|
| M5StickC Plus2 | 5 | wands: IMU, microphone, screen, buttons |
| USB-C cables | 1 per wand | power and serial reflashing |
| GL.iNet B1300 | 1 | workshop Wi-Fi and mosquitto broker |
| Demo laptop | 1 | Node-RED, whisper.cpp, VLC, projector output |
| Projector and speakers | 1 set | the visible effect |
| Effect videos | 5 | three published effects plus instructor-only extras |

Software on the demo laptop:

- IoTempower (`iot` CLI) for the wands and Node-RED;
- Node-RED 4 or newer with Dashboard 2, `node-red-contrib-prib-functions`, and
  `node-red-contrib-ring-buffer`;
- `whisper-stream-mqtt` with a local GGML model;
- a GPU with a working Vulkan driver, so transcription keeps up with speech
  (a fallback CPU-only run works but lags several seconds behind);
- VLC with the D-Bus interface;
- tmux, mosquitto clients.

The router runs mosquitto only. It does not run Node-RED or Whisper.

## 5. Delivery formats

| Format | Shape | Focus |
|---|---|---|
| **Short demo/lecture** (30–45 min) | Instructor-led demo with audience participation | See the pipeline, cast the spells, group participation |
| **Standard lab** (90 min) | Teams share the five wands and the dashboard | Phases 1–4, one taught spell per team |
| **Half-day lab** | Teams own a spell end to end | Add words, gesture, video; measure latency; short show-and-tell |

The formats are a suggestion, not a timetable. The room and the energy decide
the pace.

## 6. Where this fits

The workshop is a compact application of the same stack used in
[Mastering IoT Solutions](../mastering-iot-solutions/README.md): pre-provisioned
M5StickC nodes, a local broker, and Node-RED. It adds local speech recognition
and a sensor-fusion step, and it makes the latency and privacy questions of edge
AI concrete.
