# Magic Wands – Voice and Gesture on the Edge

[Workshop Overview](./workshop-overview.md) | [Instructor Guide](./INSTRUCTOR-GUIDE.md)

A portable edge-computing demo about making a room react to a wand. Use it at
a fair, a student-recruiting event, an in-class session, or another celebration
with an educational focus. Five **M5StickC Plus2** wands stream motion and
audio over the workshop Wi-Fi. A **local Whisper** server turns speech into
text, **Node-RED** fuses the spoken spell with the traced gesture, and **VLC**
plays the effect on the projector. No cloud, no account, no data leaves the
room.

The full spatial-computing and edge-AI workshop is a later extension and
remains in draft.

The main experience lives on **wand 01** (gesture and microphone). The other
wands stream motion and show that magic can be taught – the audience can learn
the gestures, even if only one wand speaks.

## The room

```mermaid
graph TD
    W["5 × M5StickC Plus2<br/>wand01: IMU + mic<br/>wand02–05: IMU"]
    R["GL.iNet B1300<br/>Wi-Fi + mosquitto<br/>192.168.114.1:1883"]
    P["Demo laptop<br/>Node-RED, whisper, VLC"]
    S["Projector and speakers"]

    W -->|"wandNN/mru/gyro<br/>wand01/mic/audio"| R
    R -->|"MQTT"| P
    R -->|"MQTT commands"| W
    P --> S
```

Two Wi-Fi networks, one router:

- **Sticks:** `iotempire-b1300` (2.4 GHz, password `iotempire`).
- **Laptops:** `iotempire-b1300-5g` (5 GHz, password `iotempire`).
- **Broker:** mosquitto on the router at `192.168.114.1:1883`. Node-RED and
  whisper run on the demo laptop, not on the router.

## Phase 1 – See the wand

1. Join `iotempire-b1300-5g` on your laptop.
2. Open the dashboard: `http://localhost:40080/nodered/dashboard`. The editor
   is at `http://localhost:40080/nodered` (`admin` / `iotempire`).
3. Pick up a wand. Its screen shows its number (`wand-01` … `wand-05`).
4. On the **Main** dashboard page, watch the raw motion charts. Tilt, turn and
   push the wand. Every wand has its own chart; they all publish to
   `wandNN/mru/gyro` and `wandNN/mru/acc`.

The stick is a normal IoTempower node: `node.conf` selects the board,
`setup.cpp` declares the devices, and the firmware publishes under the node's
topic. It connects to the router, gets an address, and finds the broker as
`_gateway`.

## Phase 2 – Trace a gesture

The gesture wands (`wand01` and `wand03`) turn motion into a short string of
letters:

| Letter | Motion |
|---|---|
| `u` / `d` | tilt up / down |
| `l` / `r` | turn left / right |
| `f` / `b` | push forward / back |
| `x` | neutral, ignored |

The stick keeps the last **16 non-neutral letters** in a buffer. If you stop
moving for about twelve seconds, the buffer clears. Trace a gesture in one
smooth movement; do not wait between the strokes.

On the **Demo** dashboard page, the current gesture string appears under
`wand01 gesture` and `wand03 gesture`.

## Phase 3 – Speak a spell

`wand01` also sends microphone audio to the demo laptop. Whisper turns it into
text and publishes it to `wand01/mic/whisper`. Node-RED collects the words into
a short-lived bag and looks for a spell.

Say one of the phrases below clearly. The transcript and the detected spell
appear on the Demo page, so you can see what the room heard.

## Phase 4 – Fuse voice and gesture

A spell is cast only when **both** happen:

1. Whisper recognises the spoken phrase, and
2. the gesture buffer contains the matching movement pattern.

Trace the gesture first (or while speaking), then say the words. If you
hesitate too long, the buffer clears and nothing happens.

| Spell | Say | Trace | Effect |
|---|---|---|---|
| Fireball | “Blaze and burn, fireball” | `r u l d f b` | Fiery dungeon explosion |
| Water wave | “Water torrents, surge and drown” | `u d r u d r l` | Tidal wave |
| Thunderbolt | “Thunder crack and lightning strike” | `l r l r d u` | Lightning in the dungeon |

The instructor may configure additional private easter-egg spells for a
specific event. They are not part of the published material and are announced
in the room, not in this workbook.

The matcher is forgiving: a small edit distance is allowed (2–5 letters,
depending on the spell), so the wand does not have to be perfect. The letters
depend on how you hold the wand and which axis you move; watch the
`wand01 gesture` string on the Demo page and rehearse one axis at a time. The
buffer keeps its letters for about twelve seconds, which leaves room for
Whisper's latency.

## Phase 5 – Teach the room a new spell

Pick one, or make your own:

- **New words for an existing spell.** Open the `spell detector` function in
  Node-RED and add an alternative to a spell's word list. Deploy, then say it.
- **New gesture for an existing spell.** Edit the `generate pattern check jobs`
  function and change the pattern. Rehearse it; the buffer is only 16 letters.
- **New effect.** Put a video into the `effects/videos` folder (or point
  `WAND_VIDEO_DIR` at another folder), add its filename to the `select file`
  function, and deploy.
- **Measure the lag.** Use a phone stopwatch or a timestamp in the debug panel:
  from the end of the spoken phrase to the video start. Where does the time go –
  microphone buffer, Whisper step, MQTT, Node-RED, VLC?

## What is happening under the hood

- **Firmware:** IoTempower on the M5StickC Plus2. The IMU samples at about
  1 kHz; filters map the axes to gesture letters and publish a CSV value on
  `wandNN/mru/gyro`. The microphone sends 2048-byte chunks of 16 kHz mono audio
  on `wand01/mic/audio`.
- **Transport:** MQTT publish/subscribe through mosquitto on the router. The
  topic prefix is the node name, so `wand01/...` belongs to wand 01.
- **Speech:** `whisper-stream-mqtt` runs on the laptop, listens to
  `wand01/mic/audio`, and publishes JSON transcripts on `wand01/mic/whisper`.
  The model runs locally.
- **Fusion:** Node-RED keeps a ring buffer per wand, compares the buffer with
  the pattern for the recognised spell, and calls `dbus-send` to make the
  running VLC instance open the effect video.
- **Playback:** VLC runs fullscreen with the D-Bus control interface; the
  projector shows the effect and the laptop speakers play the sound.

## Troubleshooting

| Symptom | Check |
|---|---|
| The wand never appears on the dashboard | Is it on `iotempire-b1300` (2.4 GHz), not the 5 GHz network? Does its screen show the node id? |
| No motion charts, but the stick is online | Is the topic `wandNN/...` the same number as the stick? Is Node-RED connected to `192.168.114.1`? |
| The transcript never appears | Is whisper running on the demo laptop? Is the audio topic `wand01/mic/audio`? Is the laptop on the workshop network? |
| The words are recognised but nothing happens | Did you trace the gesture *and* keep it in the 16-letter buffer? Is the pattern the one in the spell table? |
| The spell fires but no video | Is VLC running fullscreen? Does `WAND_VIDEO_DIR` point at the video folder? |
| The video path has spaces | Keep the path unchanged; VLC accepts the quoted file URI used by the flow. |

## Privacy and safety

Audio is processed on the demo laptop and never uploaded. The broker is local
to the workshop network. Treat the room as the boundary: do not record
participants without their consent, and delete test recordings after the
session. The wands are low-power devices; the only physical risk is a stick
flying off a desk during an enthusiastic cast.

## Credits

Built on [IoTempower](https://iotempower.us), [whisper.cpp](https://github.com/ggml-org/whisper.cpp),
[Node-RED](https://nodered.org), and [Mosquitto](https://mosquitto.org).
The wand model is `m5-wand.stl` in the workshop configuration folder.
