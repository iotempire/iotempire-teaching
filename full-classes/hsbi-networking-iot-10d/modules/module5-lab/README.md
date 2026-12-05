# Module 5 lab - five prepared sketches

> **Highly experimental.** This is the first run of the hands-on half. Bugs and errors are
> expected and are part of the fun. If something does not work, read the error, try the prompt in
> the module's [Ask an LLM](../05-wireless-technologies-and-espnow.md#ask-an-llm---then-verify)
> section, then the backup at the bottom of this page.

Four projects, all the same board configuration, one `src/main.cpp` each:

| Folder | What it does |
|---|---|
| `screen-mqtt/` | Subscribes to `<node>/led/set` and fills the screen; button A publishes `<node>/button` |
| `espnow-sender/` | Sends a counter to the receiver's MAC once a second; button A sends immediately and publishes `espnow/button` |
| `espnow-receiver/` | Shows the counter; a button frame turns the top half green. With `#define BRIDGE 1` it also publishes `<node>/espnow` and turns the bottom half blue on `espnow/button` |
| `ds18b20/` | Stretcher: reads the Grove temperature probe and publishes `<node>/temp` |

The StickS3 has **no user LED** - the screen is the output. Green and blue on the receiver are
the two paths of one button press: top half green = the ESP-NOW frame, bottom half blue = the
same press through the broker. Counter frames only update the text, and 1.5 s after a press the
screen goes back to black.

## 1. One laptop per pod: the toolchain

Start this before the lecture, it downloads in the background.

Install the CLI once per laptop - skip this if `pio --version` already works:

```sh
uv tool install --with pip platformio
uv tool update-shell          # then restart the shell
pio --version                 # an existing pio on PATH is also fine
cd screen-mqtt
pio run                       # compile only - pulls the ESP32-S3 toolchain
```

`pio run` needs no board. Python 3.14 is fine: current PlatformIO Core (6.2.0) has no upper bound, and these sketches were compiled with it on 3.14.10 (2026-12-02). Older forum posts still say 3.13 - that advice predates the fix.

On Linux you may see a `99-platformio-udev.rules` warning; if the board is not found later,
install the rules once:

```sh
curl -fsSL https://raw.githubusercontent.com/platformio/platformio-core/develop/platformio/assets/system/99-platformio-udev.rules \
  | sudo tee /etc/udev/rules.d/99-platformio-udev.rules
sudo udevadm control --reload-rules && sudo udevadm trigger
```

## 2. The board: M5StickS3 is not an official PlatformIO board

The `platformio.ini` in every folder uses the M5Stack-documented workaround: the generic
`esp32-s3-devkitc-1` target, 8 MB partitions, `qio_opi` PSRAM, USB CDC on boot, and M5Unified.
Do not "improve" the `platform` line - it is pinned to `6.12.0` because the ESP-NOW callback in
`espnow-receiver` uses the arduino-esp32 2.x signature.

- **Upload says `No serial data received`:** the board is not in download mode. Hold the side
  reset button for about two seconds, release when the green status LED blinks, retry.
- **It still boots the old M5 demo:** `pio run -t erase && pio run -t upload`.
- **Monitor stays empty:** close the monitor before uploading, then `pio device monitor`. The
  port is the USB CDC port, `115200`.

### Which state is the board in?

The LED alone does not tell you - it also shows charging. The screen does.

| State | LED | Screen |
|---|---|---|
| Running | off, or charging | `booting`, `wifi ...`, or the status bar |
| Download mode, ready for `pio run -t upload` | green, blinking | dark |
| Switched off | off | dark |

The side button is three buttons in one (M5PM1 default): **single click** resets the running
sketch (and powers on when off), **double click** switches off, **long press** enters download
mode. A click while in download mode did not leave it in our test - switch off and on again.

The battery keeps the board alive while it is unplugged, so replugging is not a reset. After an
upload, always switch off and on: double click, then a single click.

### Test without an AP (desk check)

The sketches do not need a router to prove the radio works. After 20 s without Wi-Fi they switch
to a fixed channel and say so on the screen.

1. In `espnow-receiver`, set `#define BRIDGE 0` (no MQTT attempt), flash, and note the MAC on the
   screen.
2. Put that MAC into `espnow-sender/include/secrets.h` as `PEER_MAC`, flash the sender.
3. Both boards boot with `no wifi ch1`; the sender prints `sent #n` every second and the receiver
   shows the counter. Press A on the sender: the top half of the receiver turns green.

Both boards must take the same path. If one joins the pod AP and the other does not, they end up on
different channels and see nothing - power-cycle both before the test.

## 3. Your values

In each project, copy `include/secrets.h.example` to `include/secrets.h` and fill in:

- `WIFI_SSID` / `WIFI_PASS` - your pod's 2.4 GHz network,
- `MQTT_HOST` - usually `192.168.14.1`,
- `NODE_NAME` - unique inside the pod (`stick-a`, `stick-b`, ...),
- `PEER_MAC` - only in the sender: the receiver prints its MAC on screen and over serial.

`secrets.h` is git-ignored. Never commit a Wi-Fi password.

## 4. Quick commands

```sh
pio run -t upload                         # flash the current folder
pio device monitor                        # 115200, Ctrl+C quits

# from the laptop, against the pod broker
mosquitto_pub -h 192.168.14.1 -t stick-a/led/set -m green
mosquitto_sub -h 192.168.14.1 -v -t '#'
```

The sketches print a boot trace and a heartbeat, so the monitor is the first debugging tool:

```text
[boot] screen-mqtt
[boot] node stick-a, wifi pod14, broker 192.168.14.1:1883
[wifi] ok, ip 192.168.14.23, rssi -54, channel 6
[mqtt] connecting to 192.168.14.1:1883 ...
[mqtt] failed - broker down or wrong MQTT_HOST? retry in 10 s
[alive] 5s wifi=ok mqtt=down heap=314688
[btn] A pressed
[btn] mqtt not connected - not published
```

## 5. Troubleshooting, in the order it usually bites

| Symptom | First thing to check |
|---|---|
| No port at all | USB cable is data, not charge-only; udev rules (Linux); `pio device list` |
| `Failed to connect ... No serial data received` | download mode (above); hold reset while the upload starts |
| Upload works, screen black | download mode - see section 2. When the app runs the screen shows `booting`; only then blame Wi-Fi (wrong SSID/password shows `wifi FAILED`) |
| No `[alive]` lines in the monitor | Wrong port, or the monitor was opened before the board reset; close it and reopen. Baud is 115200 |
| Monitor empty right after an upload | The S3 stays in download mode. Power-cycle as in section 2; `esptool.py run` does not start it |
| MQTT never connects | broker IP, port 1883, and that the router's Mosquitto is running |
| Screen ignores `mosquitto_pub` | topic must be exactly `<NODE_NAME>/led/set`; check with `mosquitto_sub -t '#'` |
| ESP-NOW silence | both boards on the same AP/channel; `PEER_MAC` copied from the receiver; antenna not shielded by the case |
| Receiver shows green but nothing in MQTT | `#define BRIDGE 1`, and `MQTT_HOST` in the receiver's `secrets.h` |

## 6. Backup

- **A second pre-flashed board** from the instructor: it still shows the demo while you fix yours.
- **M5StickC Plus/Plus2** (ESP32, not S3): `board = m5stick-c`, and it has a real red LED on
  **GPIO10, active low** (`digitalWrite(10, LOW)` lights it). The code above is for the S3; ask
  before switching boards.

## 7. DS18B20 stretcher wiring

The instructor solders the probe to a Grove protoboard: **yellow = data (GPIO9)**, black = GND,
and a **4.7 kOhm** resistor from data to the sensor supply. Power the sensor from **3.3 V**
(HAT2 pin 13) - a data line pulled to 5 V can damage the ESP32-S3. If a board is labeled 5 V,
ask first.
