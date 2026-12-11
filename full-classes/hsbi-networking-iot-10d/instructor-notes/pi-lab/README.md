# Raspberry Pi pod servers - image and roll-out plan

> Instructor note for the 15× Pi 4 fleet. **Status 2026-12-10: deferred to the next-run review; the
> 15-Pi plan is not active.** Items marked "verify" have not been run on a Pi yet. Verified on
> 2026-11-30: the DietPi keys in §3 came from the current
> `dietpi.txt`; the installer contents in §4 came from `bin/iot_install`; the KickCAT recipe is
> in [`../module6-kickcat-lab/`](../module6-kickcat-lab/README.md).
>
> Decisions taken 2026-11-30: Node-RED stays at `/nodered`; Mosquitto and the access point are
> never started; every Pi is identical (`192.168.14.50`, one hostname), installed one at a time
> behind the test router.

## 1. What the Pi is for - and what it is not for

**Not for Modules 5–7.** Every simulator in those days is Python (`pymodbus`, `aiocoap`,
`paho-mqtt`, ESP-NOW sketches), and Module 7's one-node deployment runs from a laptop. Do not
make a Pi a dependency of those days; it would add hardware to modules whose whole point is that
they work without a lab.

**For the final project.** There the Pi earns its place:

- an always-on IoTempower host (PlatformIO, `system.conf`, node folders, OTA) - the pod stops
  depending on a laptop that leaves the room;
- Node-RED on the pod's own LAN, so the shared Optiplex cluster stops being the only home for
  dashboards;
- a Linux box the pod keeps after the course, which is also the reuse story in
  [D29](../00-architecture-decisions.md#d29).

Optional stations: KickCAT fieldbus trainer ([`../module6-kickcat-lab/`](../module6-kickcat-lab/README.md)),
wired-vs-Wi-Fi measurement pair. Those are instructor equipment, not student prerequisites.

## 2. Base image

**DietPi.** It is the one distribution where "15 identical cards, unattended, software already
selected" is a supported workflow (`dietpi.txt` + `Automation_Custom_Script.sh` +
`dietpi-software`), and the IoTempower installation docs name DietPi and Raspberry Pi OS Lite as
the supported bases (the prebuilt Pi image is deprecated upstream). Note in the image README that
DietPi is Debian underneath: `apt`, `systemctl`, `/etc` and the course's vocabulary still apply.

## 3. One image, truly - no per-card identity

All pod routers run the class LAN `192.168.14.0/24` with the router at `.1` (Module 2). A Pi
therefore sees the same network in every pod, and because you install them **one at a time**
behind the test router, they can all be the same machine:

| Setting | Value on every Pi |
|---|---|
| Address | `192.168.14.50/24`, gateway `192.168.14.1` |
| DNS | `192.168.14.1`, fallback `1.1.1.1` |
| Hostname | `podpi` (or `iot`) - the same everywhere |
| Broker | `_gateway` → `192.168.14.1` |

`.50` is outside the default DHCP pool (`100`–`249`), so it cannot collide inside a pod. There is
**no per-card file to edit**: the card is the image.

Two consequences to accept knowingly:

- **Two Pis on one network collide** (same IP and hostname). That is fine one-at-a-time and fine
  in class because pods are isolated - but label each SD card physically, and never put two pod
  PIs on the same switch for a joint session.
- **The image is only valid behind the class LAN.** On your home network or on a different
  subnet the Pi is unreachable. Recovery in §8.

If you later want per-pod names (`pod07.local`), it is a `podid` file plus a oneshot - but it
buys nothing for the class, and it costs you 15 edits.

## 4. What to bake

**IoTempower, installed as the student user.** The installer is user-scoped (`~/iot`,
`~/.platformio`, `~/.node-red`), so run it as the user students log in as:

```sh
useradd -m -s /bin/bash iot
echo 'iot:iotempire' | chpasswd          # classroom password; use keys where you can
su - iot -c 'curl -L https://now.iotempower.us | bash -s -- --default'
```

What `--default` brings, from the installer source:

- **PlatformIO** plus the `espressif32` and `espressif8266` platforms - the reason to bake it;
- **Node-RED** via npm into `~/iot/nodejs`, with dashboard 2 and the InfluxDB connector,
  served at **`/nodered`**;
- **Mosquitto** installed as a package, and the gateway services started from IoTempower's tmux
  service menu;
- optionally **Caddy** (part of `--services`).

Four things to get right:

1. **Node-RED at `/nodered` is the decision.** Keep the installer's
   `httpAdminRoot`/`httpNodeRoot`, and put the full URL in the motd so nobody hunts for a
   missing Node-RED.
2. **Do not also install DietPi's Node-RED** (`dietpi-software` 123). A second instance at
   `/mnt/dietpi_userdata/node-red` fights for port 1880.
3. **Never start Mosquitto or the access point.** IoTempower launches services from its tmux
   menu; simply do not start those two. The router is the broker and the AP. **Verify once** that
   the Debian package did not enable a system unit anyway: `systemctl is-enabled mosquitto` - if
   it says `enabled`, `systemctl disable --now mosquitto`.
4. **The tmux service manager is right for a development host, wrong for an unattended pod
   server.** If Node-RED only exists inside the `iot` tmux session, it dies at reboot and takes
   the pod's dashboards with it. Add a systemd unit for Node-RED (`User=iot`,
   `ExecStart=/home/iot/iot/nodejs/node_modules/.bin/node-red`, `Restart=always`), then
   **verify** `systemctl status nodered` after a cold boot before cloning. PlatformIO does not
   need a service.

Install the rest:

```sh
apt install -y avahi-daemon mosquitto-clients iperf3 tcpdump tmux
uv venv /opt/iot/venv && uv pip install --python /opt/iot/venv/bin/python \
  paho-mqtt pymodbus aiocoap canopen
```

Avahi gives `podpi.local` without touching the router; the static address gives the same URL
everywhere.

## 5. Build the golden master

1. Flash one card, boot it on the test router (static `.50` - the test router must be on
   `192.168.14.0/24`, which is the point of the test router).
2. Run the IoTempower install as `iot`.
3. Resolve the four items in §4: keep `/nodered`, no second Node-RED, no Mosquitto/AP start, and
   a Node-RED systemd unit.
4. Install the rest of §4.
5. Cold boot twice, run the §7 list, power off, clone.

Do the install **on the test router**, not on your home LAN: the image is static and will not
reach the internet anywhere else.

## 6. Hand-out

Nothing per card. Write `podpi` on the SD and the case (so you can tell them apart), plug it into
the pod router's LAN port, and verify the §7 list once per pod during Module 7's check-in. If a
pod router is on a different subnet, see §8.

## 7. Verification and burn-in (Mon–Fri)

Per card, five minutes:

- `ip -4 a` shows `192.168.14.50/24`; `ping -c1 192.168.14.1`; `resolvectl query podpi.local` or
  `getent hosts podpi.local`;
- `hostname` is `podpi`; `systemctl --failed` is empty;
- `curl -s -o /dev/null -w '%{http_code}' http://192.168.14.50:1880/nodered` → `200`;
- `systemctl is-enabled mosquitto` → `disabled` (or not installed);
- `su - iot -c 'pio --version'`; `su - iot -c 'iot --version'` (if the installer put `iot` on the
  PATH for that user);
- `/opt/iot/venv/bin/python -c 'import paho.mqtt.client, pymodbus, aiocoap, canopen'`;
- `vcgencmd measure_temp`, `free -h`, `df -h /`.

Burn-in until Friday: leave them running, then **power-cycle each three times** and repeat the
list - the point is that a brownout in class does not need a technician. Check
`dmesg | grep -i mmc` for SD errors; a card logging I/O errors is a card to replace now.

## 8. Recovery

- **Different subnet:** the Pi is unreachable but healthy. Boot with a monitor (or edit the card
  on another machine) and set the interface to DHCP with `dietpi-config`; the rest of the image
  is unchanged.
- **Two Pis on one network:** unplug one; the duplicate address is the symptom, not the disease.
- **SD card dead:** re-clone. That is the whole point of the identical image.
- **Node-RED missing after reboot:** check the systemd unit, not the install - the binaries live
  in the `iot` home, so only the service can be wrong.

## 9. Open items

- **PlatformIO pins** (`espressif32@6.4.0`, `espressif8266@4.0.1`): check locally with
  `pio platform list` against one known-good flash before cloning.
- **`iot` on the PATH for non-interactive shells:** the installer adds a shell function; confirm
  `su - iot -c iot` works, otherwise add a wrapper in `/usr/local/bin`.
- **Whether pods actually get a Pi this run** - Module 7 is the earliest sensible date, and the
  module currently names "laptop or class host". Add "or the pod's Pi" only if the hand-out
  happens before 2026-12-14.
