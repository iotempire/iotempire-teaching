# Instructor Guide: Magic Wands – Voice and Gesture on the Edge

[← Back to Workbook (README.md)](./README.md) | [Workshop Overview](./workshop-overview.md)

This guide covers the demo setup and a standard lab run. It assumes the
configuration and scripts in the `magic-wand-workshop` folder (synced to
`~/iot-systems/magic-wand-workshop` on the demo PC).

## 1. What the room needs

- **GL.iNet B1300**: Wi-Fi `iotempire-b1300` (2.4 GHz, sticks) and
  `iotempire-b1300-5g` (5 GHz, laptops), password `iotempire`, LAN
  `192.168.114.0/24`, mosquitto on `192.168.114.1:1883`.
- **Demo laptop**: Node-RED, whisper, VLC, a projector output, and the
  `magic-wand-workshop` folder.
- **Five M5StickC Plus2**: wand 01 has the microphone and gesture pipeline;
  wand 03 mirrors the gesture string; wand 02/04/05 stream raw IMU.
- **Effect videos** in `effects/videos` (or `WAND_VIDEO_DIR`).

The router runs **mosquitto only**. Do not start Node-RED or Whisper on the
router.

## 2. One-time setup of the demo PC

### 2.1 System packages

```bash
# Arch / CachyOS
sudo pacman -S --needed nodejs npm vlc tmux mosquitto sox espeak-ng \
    vulkan-icd-loader vulkan-radeon

# Debian / Ubuntu
sudo apt install nodejs npm vlc tmux mosquitto-clients sox espeak-ng \
    libvulkan1 mesa-vulkan-drivers
```

`sox` and `espeak-ng` are only needed for the audio test and the whisper
benchmark, not for the demo. VLC is required. The Vulkan packages are what make
the voice path fast; see §2.3.

### 2.2 Node-RED

Install Node-RED through IoTempower (probably already happened - this is preferred):

```bash
iot x iot_install --node-red
```

or use a distribution package. The flows need **Node-RED 4 or newer**,
Dashboard 2, `node-red-contrib-prib-functions`, and
`node-red-contrib-ring-buffer`.

Check and install the modules plus the flows:

```bash
cd ~/iot-systems/magic-wand-workshop
./setup-demo-pc.sh                # read-only check
./setup-demo-pc.sh --install      # modules + flow import
```

`--install` imports `all-flows.json` into `~/.node-red/flows.json` and keeps
the previous file as `flows.json.bak`. Use `--force-import` to replace an
existing flow file.

Node-RED lives under `/nodered` on both the editor and the HTTP nodes. The URL
is the Caddy front end that IoTempower's `web_starter` starts (Node-RED itself
listens on `1880` internally; `40080` proxies `/nodered/*` to it):

- editor: `http://localhost:40080/nodered` (`admin` / `iotempire`)
- dashboard: `http://localhost:40080/nodered/dashboard`

### 2.3 Whisper

The runtime binary is `whisper/bin/whisper-stream-mqtt` with its libraries in
`whisper/bin/lib/`. It is built against whisper.cpp 1.9.1 with the **Vulkan**
backend and synced with the folder. The model is **not** synced:

```bash
mkdir -p ~/.cache/whisper
# copy large-v3-turbo-q5_0.bin there, or set WHISPER_MODEL
```

Check:

```bash
./whisper/check.sh wand01
```

The GPU path needs the Vulkan loader and a driver (Arch/CachyOS:
`vulkan-icd-loader` plus `vulkan-radeon` for AMD, `vulkan-intel` for Intel).
Without a working GPU whisper still runs, but on the CPU it needs about 6 s for
a 3 s window and falls behind the speaker:

| Backend | large-v3-turbo-q5_0 |
|---|---|
| Vulkan (demo laptop) | 0.6 s per window |
| CPU, 8 threads | 6.0 s per window |
| CPU, 16 threads | 3.9 s per window |

Measure on the actual demo machine before a session (needs only `mosquitto`,
`sox`, `espeak-ng`; it uses a private broker and no stick):

```bash
./tools/bench-whisper.sh --gpu
```

Always start whisper through `whisper/run.sh` (which `start_all` does). It sets
`GGML_BACKEND_PATH`; the bare binary otherwise falls back to the CPU without an
obvious error. If the whisper window shows
`whisper_backend_init_gpu: ... no GPU found`, you are on the CPU path.

If the binary has to be rebuilt:

```bash
./tools/build-whisper.sh
```

The whisper.cpp source tree is not synced (only `whisper/bin/` is), so the
script downloads v1.9.1 again and needs the Vulkan headers; it falls back to a
CPU-only build if it cannot find them, which is why the speed table above is
worth re-checking after a rebuild. Build on the machine that has both extracted
header packages under `whisper/vendor/` (`vulkan-headers` and
`spirv-headers`) plus `glslc`; the resulting `whisper/bin/` syncs to the demo
laptop.

The older 1.7.4 library that shipped with an earlier Python wheel loaded the
model but produced zero segments. Do not go back to it.

### 2.4 Videos and model paths

`start_all` exports `WAND_VIDEO_DIR` (default `effects/videos`) to Node-RED.
The flow's `select file` function reads it; there is no hardcoded home
directory. Keep the folder in sync or set the variable in `workshop.env`.

## 3. Pre-flight checks

On the demo laptop, joined to `iotempire-b1300-5g`:

```bash
cd ~/iot-systems/magic-wand-workshop

./setup-demo-pc.sh          # tools, modules, flows, model
./start_all check           # mode, broker, whisper, videos

mosquitto_sub -h 192.168.114.1 -t '$SYS/broker/version' -C 1 -W 3
mosquitto_sub -h 192.168.114.1 -v -t 'wand01/#' -t 'wand03/#'
```

`iot x mqtt_listen` uses the literal broker value from `system.conf`
(`_gateway`), which only the firmware resolves. Use `mosquitto_sub -h
192.168.114.1` on the laptop.

## 4. Wand provisioning and reflashing

`system-main/system.conf` points at the B1300:

```
IOTEMPOWER_AP_NAME="iotempire-b1300"
IOTEMPOWER_AP_PASSWORD="iotempire"
IOTEMPOWER_MQTT_HOST="_gateway"
```

Because the Wi-Fi changed, sticks that still run firmware for the previous
network need a **serial** flash. One stick at a time:

```bash
cd ~/iot-systems/magic-wand-workshop/system-main/wand01
iot x deploy serial
```

Repeat for `wand02` … `wand05`. After each flash, watch the stick connect and
check from the laptop:

```bash
mosquitto_sub -h 192.168.114.1 -v -t 'wand01/#'
```

Once a stick is on the new Wi-Fi, later firmware changes can use `iot x deploy`
(OTA).

If a stick is not visible: 2.4 GHz only, correct SSID, and the node id on the
screen matches the topic. A stick with the wrong `system.conf` will not join;
reflash it over USB.

## 5. Starting the demo

```bash
cd ~/iot-systems/magic-wand-workshop
./start_all start --mode router
```

This starts one tmux session (`iot-services`) with:

| Window | Service |
|---|---|
| `web` | Node-RED (and Caddy) |
| `vlc` | fullscreen VLC with the D-Bus interface |
| `whisper` | `whisper/run.sh` for `wand01` |

Attach with `tmux attach -t iot-services`; stop with `./start_all stop`.
`./start_all status` shows the broker check and the running processes.
If no `DISPLAY`/`WAYLAND_DISPLAY` is present (for example over SSH),
`start_all` skips VLC with a warning; start it from the desktop or export the
display variables.

If `WIFI_CONNECT=yes` is set in `workshop.env`, `start_all` tries to join
`iotempire-b1300-5g` with `nmcli`. Joining in the desktop applet is more
reliable, especially over SSH.

## 6. Rehearsal sequence (5 minutes)

1. **Motion:** tilt each wand and watch its chart on the **Main** page.
2. **Gesture:** trace `l r u d` on wand 01; the string appears on the
   **Demo** page.
3. **Voice:** say “Blaze and burn, fireball”; the transcript and the detected
   spell appear.
4. **Fusion:** trace `r u l d f b`, then say the fireball phrase while the
   gesture is still fresh; the explosion video starts. The buffer is 12 s, so
   there is room for Whisper's latency.
5. **Optional extras.** The private configuration may include
   instructor-only easter-egg spells. Rehearse them privately; do not project
   or publish their phrases or videos.

Dry runs without a stick:

- In the **gesture** tab, an instructor-only inject node can fill the buffer
  for a private spell.
- In the **voice** tab, the inject nodes `blaze and burn fireball`, `burn
  firebolt`, and `reset` exercise the bag of words.

Both bypass the parts you are testing; use them to check VLC and the flow, then
go back to the real wand.

### 6.1 Rehearsal helpers

```bash
./tools/inject-spell.sh fireball      # gesture + transcript over MQTT
./tools/watch-effect.sh <part-of-filename>   # prints VLC's current URL
```

`inject-spell.sh` reaches the same nodes as a live cast. `watch-effect.sh`
exits when the current VLC URL contains the given text, which makes a
“did the effect fire?” check scriptable. `serial-peek.py` resets a stick and
prints its boot log if you need to identify which wand is plugged in.

### 6.2 If a live cast misses

The recorded live trace for fireball produced
`u, r, r, u, r, u, u, l, d, r, b, r`, not `r u l d f b`. The axes depend on how
the wand is held, and the push/pull letters (`f`/`b`) need a deliberate
acceleration. Tune in this order:

1. **Watch the letters.** Open the **Demo** page and trace slowly; the
   `wand01 gesture` string shows what the stick actually read.
2. **Rehearse the motion.** Keep the wand flat, turn from the wrist for
   `l`/`r`, tilt for `u`/`d`, and push the wand away for `f`, pull it back for
   `b`. One axis at a time; the 16-letter buffer is short.
3. **Loosen the pattern.** In the `generate pattern check jobs` function,
   raise `maxDistance` or shorten the pattern (for example `r l d`).
4. **Lower the firmware thresholds.** In `system-main/wand01/setup.cpp`, the
   gyro thresholds are `±90` and the accelerometer thresholds `±1.2` in
   `filter_interval_map_m`. Lower them (for example `±45`, `±0.8`), reflash
   `wand01` over USB.
5. **Only then change the buffer.** The ring-buffer nodes hold 16 letters and
the reset delay is 12 s (chosen to cover Whisper's latency). A longer buffer
makes accidental matches more likely.

The buffer was deliberately raised from 5 s to 12 s: Whisper needs its 3 s
window plus inference, so a 5 s buffer often expired before the transcript
arrived.

## 7. Delivery beats

1. **Cold open.** One wand, one spell, one explosion. No slides.
2. **What just happened?** Show the dashboard: motion, gesture string,
   transcript, detected spell. Name the stages.
3. **Teach the room.** Hand out the other wands; the audience learns the
   gesture while wand 01 does the speaking.
4. **The pipeline.** Open the editor. Show the MQTT nodes, the Whisper topic,
   the ring buffer, the pattern check, and the VLC call.
5. **Why local?** Latency and privacy: the audio never leaves the room; the
   model runs on the laptop.
6. **Close.** Use a group spell or an instructor-only finale; do not project
   a private phrase.
7. **Open end.** Invite a team to add a word, a gesture, or a video.

Keep the router admin password off the projector.

## 8. Troubleshooting

| Symptom | Cause / action |
|---|---|
| `start_all check` says broker not reachable | Laptop on `iotempire-b1300-5g`? Router powered? `mosquitto_sub` to `192.168.114.1`. |
| Node-RED dashboard is blank | Open `/nodered/dashboard`, not `/dashboard`. Check the Node-RED log for flow errors. |
| Flows show “unknown node type” | Run `./setup-demo-pc.sh --install`; the three modules are missing. |
| Stick connects but no topics | Check the node id and `wandNN/...`; the node may be on the wrong system.conf (reflash serial). |
| No transcript | Whisper window running? `wand01/mic/audio` arriving? Model path correct? Use `whisper/check.sh`. A second whisper instance steals the subscription (the MQTT client id is fixed); `start_all start` clears strays, and `pgrep -af whisper-stream-mqtt` shows duplicates. |
| Transcript appears but no spell | The bag of words expires after 10 s; say the full phrase quickly. |
| Spell detected but no effect | Gesture buffer empty or wrong pattern; trace and speak within ~12 s. Whisper needs a few seconds, so the buffer is deliberately longer than the old 5 s. Check the `select file` warning in the debug panel. |
| Effect starts but no video | VLC not running, or `WAND_VIDEO_DIR` wrong. Start via `start_all`, not by hand. |
| VLC fails over SSH | VLC needs a graphical session (`DISPLAY`/`WAYLAND_DISPLAY`). Start `start_all` from the laptop's desktop terminal; it skips VLC with a warning when no display is set. |
| Node-RED logs `prib-functions/filesystem` or `gitlab` errors | Harmless on Node-RED 5 / Node 26; those subnodes fail to load but `Levenshtein Distance` works. |
| Whisper lags, then stops | The model is on the CPU or the queue is behind. Check for `no GPU found` in the whisper window, run `./tools/bench-whisper.sh --gpu`, and look for `[Backlog] dropped` lines. Raising threads does not fix it. |
| Transcript is mostly `blankaudio` | The wand is picking up room noise; harmless (it matches no spell) but it clutters the log. Move the wand closer or lower `WHISPER_VAD_LEVEL`. |

## 9. Hotspot fallback

If the B1300 is not available:

```bash
./start_all start --mode hotspot
```

This PC creates the fallback hotspot configured in `workshop.env` with
`lnxrouter` and runs mosquitto locally. The default password is `iotempire`.
The sticks' `system.conf` must point at that network,
so this mode needs its own firmware build. The demo laptop reaches the broker
at `127.0.0.1`. Switching back to router mode requires reflashing the sticks
for `iotempire-b1300`; plan the mode before a session.

## 10. Maintenance notes and known limits

- **Syncthing ignores every `build/` directory.** That is why the whisper
  runtime lives in `whisper/bin/`, not `whisper/build/`. Keep new runtime
  artifacts out of `build/`.
- **`~/.node-red` is shared by every IoTempower system on the account.**
  Back it up before running `iot x iot_install --node-red`; the installer
  overwrites `settings.js`. A TODO in the IoTempower installation docs tracks
  per-system Node-RED flows and Node.js versions; until then, treat
  `~/.node-red` as demo-PC state.
- **Session bus.** `start_all` exports `DBUS_SESSION_BUS_ADDRESS` and
  `XDG_RUNTIME_DIR`, so the flow's `dbus-send` reaches VLC even when the stack
  is started from SSH. VLC itself still needs the desktop display; start from
  the desktop or export `DISPLAY`/`WAYLAND_DISPLAY`.
- **Flow timing is tuned for ASR latency.** The gesture reset is 12 s and the
effect cooldown is one trigger per 5 s. If you change Whisper's step/length,
  re-check both.
- **npm 12 blocks git and tarball dependencies.** `node-red-contrib-prib-functions`
  needs both. `setup-demo-pc.sh` passes `--allow-git=all`,
  `--allow-remote=all`, `--allow-file=all`, and `--allow-directory=all`.
- **One whisper process serves one wand.** Voice is intentionally only on
  wand 01. Multiple voice wands need multiple processes or a change to the
  topic-to-session mapping. The MQTT client id is fixed, so a second instance
  silently takes over the subscription; `start_all start` removes strays
  first.
- **GPU, not threads, is what keeps transcription real time.** Vulkan needs
  0.6 s for a 3.6 s window; the CPU needs 3.9–6.0 s and falls behind. Re-measure
  after any rebuild or driver change with `./tools/bench-whisper.sh --gpu`,
  and confirm the whisper window does not say `no GPU found`.
- **The audio queue is capped.** whisper drops the oldest audio once the queue
  reaches `WHISPER_LENGTH` (10 s) and logs `[Backlog] dropped ...`. That cap is
  what keeps a slow model from lagging minutes behind; it is not a bug.
- **Node-RED broker field is static.** It is patched to `192.168.114.1` when
  the flows are imported; the sticks use `_gateway`. If the router LAN address
  changes, re-import the flows with the new `--broker`.
- **Node-RED is served through Caddy on port 40080** (`/nodered`), which
  proxies to Node-RED's internal `1880`. Use
  `http://localhost:40080/nodered/dashboard`.
- **`effects/videos` is a symlink** on the instructor machines. If the target
  is missing, point `WAND_VIDEO_DIR` at a real folder.

## 11. Cleanup

```bash
./start_all stop
```

Leave the router running if it is shared with another session. Delete test
recordings (`whisper/mqtt_audio_*.wav`) if they contain participant voices.
