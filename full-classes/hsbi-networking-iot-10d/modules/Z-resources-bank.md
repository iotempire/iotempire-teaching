# Resources Bank – Networking and IoT Solutions

*A living cheat sheet for students and instructors. Contribute improvements through your portfolio or a pull request.*

<a id="where-to-run-the-labs-your-editors-terminal"></a>
## 💻 Where to run the labs: your editor's terminal

Run the module commands in your **editor's integrated terminal** (VS Code or Zed) - you are already inside your portfolio repo, and the router/SSH/capture commands work best from there.

- **macOS / Linux:** the built-in terminal is already a Unix shell (bash/zsh). Nothing to set up.
- **Windows:** it defaults to **PowerShell**, which cannot run the heredocs, pipes, and `<` redirects used in some labs. Point it at **Git Bash** once - **no extra install**, because Git Bash ships with Git for Windows:
  - **VS Code:** in the terminal, click the **⌄** beside **+** → *Select Default Profile* → **Git Bash** (auto-detected). New terminals then use bash.
  - **Zed (Windows):** the terminal follows your default system shell - set **Git Bash** (e.g. via Windows Terminal) as the default, or open the standalone **Git Bash** app.
  - **Also fine:** run the labs in **WSL** (`wsl`) for a full Linux shell and a real `ssh`/`tcpdump` experience.
- **PowerShell translation** (only if you must stay there): `mkdir -p Module02` → `New-Item -ItemType Directory -Force Module02`; `cmd < file` → `Get-Content file | cmd`; `time cmd` → `Measure-Command { cmd }`.

> Keep one terminal for the router SSH session and one for the laptop capture. Do not paste multi-line shell blocks with comments into a PowerShell prompt; save them to a file and run the file.

<a id="git--github-primer-template-editor-markdown-conflicts"></a>
## 🐙 Git & GitHub primer (template, editor, Markdown, conflicts)

In class we work with **GitHub on the web** and the **Git UI inside your editor** (VS Code or Zed) - commit, fetch, pull, and push from the buttons, not the terminal. **`gh` is optional**: it can create your repository, invite the instructor, and clone it, but the browser does all three as well. Command-line `git`/`gh` and SSH keys are *optional*.

### Create the portfolio from the template (not a fork)

[![Create Portfolio](https://img.shields.io/badge/1--Click-Create%20Portfolio-brightgreen?style=for-the-badge&logo=github)](https://github.com/new?template_name=iot-portfolio-template&template_owner=iotempire)

The button opens GitHub's *new repository* form with `iotempire/iot-portfolio-template` already selected - no hunting for the green **Use this template** button, and no way to fork by accident. If it ever lands you on an empty form without the template pre-selected, use [`github.com/iotempire/iot-portfolio-template/generate`](https://github.com/iotempire/iot-portfolio-template/generate) instead: same form, guaranteed to be the template.

1. **Name it exactly** `net-iot-hsbi-2026-portfolio` and make it **public** - or at least readable by the instructor. Same name for everybody; your GitHub account tells them apart.
2. **Invite the instructor.** Open `https://github.com/<YOUR-USERNAME>/net-iot-hsbi-2026-portfolio/settings/access` → **Add people** → search for **`ulno`** → role **Write** (Admin is fine too).
3. **Confirm it worked:** the repository shows `ulno` under *Settings → Access*.

> **`gh` users:** if you already have the GitHub CLI authenticated, the whole step is three lines:
>
> ```sh
> gh repo create net-iot-hsbi-2026-portfolio --template iotempire/iot-portfolio-template --public --clone
> cd net-iot-hsbi-2026-portfolio
> gh api -X PUT "repos/{owner}/{repo}/collaborators/ulno" -f permission=push   # there is no `gh repo invite`
> ```
>
> Everyone else: the button and two clicks are the normal path, and nobody needs a terminal for this.

**Reflections:** copy `Reflections/TEMPLATE.md` to `Reflections/refNN.md`; `ref02.md` is the worked example.

> A **template** gives you a fresh repo with one clean commit and no upstream link; a **fork** keeps a link to the original and the full history - not what a personal portfolio wants.

### Clone it once (if you work locally)

```sh
gh repo clone <you>/net-iot-hsbi-2026-portfolio    # the ONLY gh command you need
```

Then **open the folder in VS Code or Zed** and do everything else in the editor's Git UI. Working only in the browser is fine too - GitHub's web editor commits for you.

### Install the tools (once)

| OS | Install Git | Install `gh` |
|---|---|---|
| **Windows** | **Git for Windows** from [git-scm.com/download/win](https://git-scm.com/download/win), or `winget install --id Git.Git -e` (also installs **Git Bash**) | `winget install --id GitHub.cli`, or `scoop install gh` |
| **macOS** | `xcode-select --install`, or `brew install git` | `brew install gh` |
| **Linux** | `sudo apt install git` · `sudo dnf install git` | `sudo apt install gh` · `sudo dnf install gh` |

Set your identity once: `git config --global user.name "Your Name"` and `git config --global user.email "you@example.com"`.

### Day-to-day commits - in your IDE (recommended)

- **VS Code** - the **Source Control** view: stage, write a message, **Commit**, then **Sync/Push**; **Pull** when you sit down. ([docs](https://code.visualstudio.com/docs/sourcecontrol/overview))
- **Zed** - the **Git panel**: stage, commit, push/pull. ([docs](https://zed.dev/docs/git))
- **GitHub on the web** - edit any file and commit right in the browser; ideal for a quick fix or pasting a capture note.

**What “Git proficiency” means here.** You prove it by **edits and check-ins**, not by memorizing commands: several commits with messages that say what changed; Markdown with headings, lists, tables, code fences, and **interlinks** (including pod mates' evidence); and working in your pod with changing roles.

**Learning the pieces:** [Hello World / your first commit](https://docs.github.com/en/get-started/start-your-journey/hello-world) · [create from a template](https://docs.github.com/en/repositories/creating-and-managing-repositories/creating-a-repository-from-a-template) · [Markdown basics](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax) · [resolve a merge conflict (GitHub editor)](https://docs.github.com/en/pull-requests/how-tos/merge-and-close-pull-requests/resolving-a-merge-conflict-on-github) · [GitHub Skills](https://skills.github.com/)

> [!TIP]
> Keep your portfolio **public** (or at least readable by the instructor) and build it up with **many small commits**, each message saying what changed - a clean `git log` is itself part of the evidence.

<a id="python-environment-with-uv-optional"></a>
## 🐍 Python environment with `uv`

The integration labs use Python (`paho-mqtt`, optional `pymodbus` / `asyncua`). Use a pinned `uv` environment instead of bare `pip install`:

```sh
# install uv once (macOS/Linux)
curl -LsSf https://astral.sh/uv/install.sh | sh
# Windows (PowerShell):
#   powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"

uv python install 3.14
uv python pin 3.14
uv init --name networking-portfolio   # skip if pyproject.toml exists
uv add "paho-mqtt>=2,<3"            # pin major 2: the callback API changed in 2.0
uv add pymodbus asyncua               # only for Module 6 / the project
uv sync                               # rebuild from uv.lock after a fresh clone
uv run python iot_bridge.py
```

> Commit `pyproject.toml` and `uv.lock`; never commit `.venv/`. If you only use Node-RED and the shell, you can skip this section - but do not mix a global `pip install` into the lab instructions.

<a id="platformio-cli-and-the-sticks3"></a>
## 🔧 PlatformIO CLI and the StickS3

Module 5 needs the PlatformIO CLI. Install it **once per laptop**, not per project - skip this if `pio --version` already works:

```sh
uv tool install --with pip platformio
uv tool update-shell          # then restart the shell
pio --version                 # an existing pio on PATH is also fine
```

No `uv`? [Install it first](#python-environment-with-uv-optional). Python 3.14 is fine: current PlatformIO Core (6.2.0) has no upper bound, and the Module 5 sketches were compiled with 6.2.0 on 3.14.10 (2026-12-02). The old `ModuleNotFoundError: No module named 'cgi'` came from PlatformIO's vendored bottle; the current stack resolves bottle 0.13.5 and does not hit it.

**The board is an M5StickS3.** It is not an official PlatformIO board: the lab ships `platform = espressif32@6.12.0` with `board = esp32-s3-devkitc-1`, 8 MB partitions, `qio_opi` and M5Unified. Do not change the platform line - the ESP-NOW callback in the lab uses the arduino-esp32 2.x signature.

**Serial port.**

| System | What to do |
|---|---|
| Linux | Your user in `dialout`, plus the PlatformIO udev rules (one `curl` in the [Module 5 lab](./module5-lab/README.md#1-one-laptop-per-pod-the-toolchain)) |
| Windows 10/11 | Nothing for the S3 - it is native USB CDC. A Plus/Plus2 needs the CP210x or CH9102 driver |
| macOS | Nothing for the S3; if the port stays invisible, `admin`/`wheel` membership |

`pio device list` shows what the OS sees. **Download mode:** hold the side reset about 2 s until the green status LED blinks, then upload. If the board still runs M5's factory demo, `pio run -t erase` first.

<a id="pre-class-videos-by-module"></a>
## 🎥 Pre-Class Videos by Module

> [!NOTE]
> **Videos are external and temporary.** YouTube links get renamed, region-locked, or taken down without notice, so an entry that worked when this table was written may already be gone. Each row carries the date it was last verified (see the *Checked* column). The **guiding question**, not the exact video, is the part that matters: if a link is dead, search for the topic yourself and post a working replacement in the class channel. The written pointers and LLM prompts inside the modules are the authoritative path - a video is only ever a second opinion. Rows checked on or after 2026-12-01 carry two questions on purpose: answer them in `## Study log`, or the video was entertainment.

| Module | Topic | Video | Guiding Question | Checked |
|---|---|---|---|---|
| 1 | OSI Model Critique | [OSI Model: A Practical Perspective (Practical Networking)](https://www.youtube.com/watch?v=LkolbURrtTs) | How does layering help - or hinder - debugging an MQTT broker crash? | 2026-11-02 |
| 1 | OSI vs TCP/IP | [OSI and TCP/IP Models - Best Explanation](https://www.youtube.com/watch?v=3b_TAYtzuho) | What benefit does TCP/IP’s flexible layering bring to real-time IoT? | 2026-11-02 |
| 4 | MQTT in IoT | [What is MQTT and How It Works (Rui Santos)](https://www.youtube.com/watch?v=EIxdz-2rhLs) | How does MQTT’s pub/sub reduce integration friction compared to REST? | 2026-11-02 |
| 4 | Replacing a mock with real hardware | [Getting Started with ESP32 & MQTT](https://www.youtube.com/watch?v=OAoM5IV393o) | What’s the benefit of swapping a Python mock for an ESP32 with *no other changes*? | 2026-11-02 |
| 5 | LoRaWAN Architecture | [LoRaWAN Explained: Basics, Devices, Architecture](https://www.youtube.com/watch?v=EAby2vOeLpc) | What’s the trade-off between WiFi’s throughput and LoRaWAN’s range? | 2026-11-02 |
| 5 | Wireless Technology Choices | [Wi-Fi, Bluetooth, Zigbee, and LoRa in IoT (comparison)](https://www.youtube.com/watch?v=V7E6ytEttsA) | If a project needs a 15 km line-of-sight, which would you pick and why? | 2026-11-02 |
| 5 | ESP32 Deep Sleep Modes | [ESP32 Deep Sleep Tutorial for Low Power Projects](https://www.youtube.com/watch?v=y1R2y8dCsIg) | What sleep mode achieves 6-month battery life on your ESP-NOW soil sensor? | 2026-11-02 |
| 5 | IoT Power Optimization | [Power Management in IoT: Battery Life & Energy Harvesting](https://www.youtube.com/watch?v=a7PTizUNfsI) | Why is frequency scaling often unused in IoT? What’s cheaper instead? | 2026-11-02 |
| 6 (optional) | OPC-UA for Beginners | [The ABCs of OPC UA (RealPars)](https://www.youtube.com/watch?v=_rQHcKwvRJw) | How is an OPC-UA node different from a Modbus register? | 2026-11-02 |
| 6 | Modbus, screened in the slot | [What is Modbus and How does it Work? (RealPars)](https://www.youtube.com/watch?v=txi2p5_OjKU) | What travels on the wire that the video never draws? · Who decides the meaning of a bit - the device or the reader? | 2026-12-11 |
| 6 | RS-485, the maker-to-industrial break | [(502) Soil Moisture Sensors and RS485 Modbus on ESP32 (Andreas Spiess)](https://www.youtube.com/watch?v=tDR09WTAcpA) | He moves from bad sensors to an addressable bus with a long cable. Which problems does RS-485 fix, and which ones does it leave alone? · Where does his build switch from Modbus registers to MQTT, and which two things did the datasheet have to supply? | 2026-12-11 |
| 6 | EtherCAT functional principle | [EtherCAT Functional Principle (2D) (Beckhoff / ETG)](https://www.youtube.com/watch?v=z2OagcHG-UU) | How does one frame update many slaves without stopping at any of them? · What does the working counter prove, and what does a counter that never changes tell you? | 2026-12-11 |
| 7 | Raspberry Pi Gateway | [Raspberry Pi IoT Server: InfluxDB, MQTT, Grafana, Node-RED & Docker](https://www.youtube.com/watch?v=_DO2wHI6JWQ) | What job does the gateway perform that neither the sensor nor the cloud can do alone? | 2026-11-02 |
| 3 | Overlay: how it works (Tailscale) | [How Tailscale Actually Works](https://www.youtube.com/watch?v=b2Im4vGpXn8) | Which part is the control plane, which is the data plane? · When hole punching fails, where does the packet go - and who can read it there? | 2026-12-01 |
| 3 | Overlay: the basics (NetBird) | [What is an Overlay Network?](https://www.youtube.com/watch?v=PNMnqoiF0ck) | What does the overlay add that the physical network lacks? · Why does it need a coordination service at all? | 2026-12-01 |
| 3 | Overlay: architecture (NetBird) | [NetBird Explained](https://www.youtube.com/watch?v=CFa7SY4Up9k) | Which of the four components would you run yourself if you self-hosted? · What is the difference between the signal service and the relay? | 2026-12-01 |
| 3 | Overlay: comparison | [Tailscale and ZeroTier explained](https://www.youtube.com/watch?v=wKaMnfPYDos) | Which control plane would you trust, and why? · What changes when the relay belongs to someone else? | 2026-12-01 |
| 4 | MQTT essentials (video series) | [HiveMQ - MQTT Essentials](https://www.hivemq.com/blog/mqtt-essentials-video-series) | Which QoS for a doorbell, and which for a billing event? · What does retain do for a late subscriber - and what does it not do? | 2026-12-01 |
| 5 | ESP-NOW getting started | [Getting Started with ESP-NOW (Random Nerd Tutorials)](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) | Which steps does ESP-NOW skip compared with joining Wi-Fi? · Why must both boards sit on the same channel? | 2026-12-01 |
| 7 | IoTempower in practice | [Teaching the IoTempower Way](https://video.iotempower.us) | Which parts does the framework generate, and which does the student still decide? · What would you have to write yourself in a raw PlatformIO project? | 2026-12-01 |

<a id="rfcs--standards-every-student-should-glance-once"></a>
## 📖 RFCs & Standards Every Student Should Glance Once

| RFC/Document                                                    | Focus                                                                              | Why it Matters                                                                         |
|---------------------------------------------------------------------|-----------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------|
| [RFC 1918](https://tools.ietf.org/html/rfc1918)                     | Private IPv4 networks (`192.168.x.x`, `10.x.x.x`)                                    | Gateway NAT + port forwarding depends on reserving private IP blocks (Module 2).                |
| [RFC 3439 Section 3](https://tools.ietf.org/html/rfc3439#section-3) | "Layering Considered Harmful"                                                         | Forces students to question if OSI layers help or hinder engineering *in practice* (Module 1).  |
| [RFC 1958](https://tools.ietf.org/html/rfc1958)                     | Architectural principles of the Internet (end-to-end principle)                          | Explains why TCP/IP succeeded over rigid OSI stacks (Module 1).                            |
| [MQTT v5.0 Spec](http://docs.oasis-open.org/mqtt/mqtt/v5.0/mqtt-v5.0.html) | Publish/subscribe, QoS levels, session management                                       | Defines how ESP32 MQTT clients in Modules 4–9 must behave.                                   |
| [LoRaWAN 1.0 Spec](https://lora-alliance.org/resource-hub/)        | Physical layer, MAC commands, ADR                                                    | Helps debug why LoRaWAN range sometimes jumps 2 km suddenly (Module 5).                      |
| [OPC-UA Part 3](https://www.opcfoundation.org/ua/part3/)           | Address space and data model                                                          | Explains what an OPC-UA node/tag means (Module 6, optional).                                        |
| [ESP32 Technical Reference](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf) | Power states, clock domains, sleep modes                                               | Each µA in deep sleep; core text for Module 5 optimizations.                                 |

## 🛒 Cheat Sheets & Quick References

### 📌 Hardware Quick Guides
- [ESP32 Pinout](https://www.etechnophiles.com/esp32-gpio-pinout-datasheet/) – A0–A3, GPIO, power domains.
- [RPi 4 Pinout](https://www.raspberrypi.com/documentation/computers/os.html#gpio-and-the-40-pin-header) – UART, I2C, power pins.
- [LiPo vs Coin Cell](https://www.ti.com/lit/an/slyt670/slyt670.pdf) – Discharge curves, self-discharge.

<a id="networking-snippets-copypaste"></a>
### 📌 Networking Snippets (Copy/Paste)
- Ping sweep to find ESP32 IP:
  ```bash
  nmap -sn 192.168.1.0/24 | grep "IoT"
  ```
- Find open ports on Pi:
  ```bash
  sudo netstat -tulnp | grep mosquitto
  ```
- Port forward Pi 1883 → WAN:
  ```bash
  sudo iptables -t nat -A PREROUTING -p tcp --dport 1883 -j DNAT --to-destination 192.168.1.100:1883
  ```
- Enable Avahi for Pi host naming:
  ```bash
  sudo apt install avahi-daemon avahi-utils
  ```

<a id="ssh--tunneling"></a>
### 📌 SSH & tunneling

**Keys first.** Generate once, copy the public key to the router, then use the key for every login:

```bash
ssh-keygen -t ed25519 -C "pod07-laptop"
ssh-copy-id root@192.168.14.1
ssh root@192.168.14.1          # no password prompt now
```

**The three forwards.**

```bash
# Local: put the router's broker on your laptop's localhost:1883
ssh -L 1883:192.168.14.1:1883 root@192.168.14.1

# Remote: let the class host reach the router's broker on its localhost:11883
ssh -R 11883:192.168.14.1:1883 <user>@<class-host>

# Dynamic: a SOCKS proxy on localhost:1080
ssh -D 1080 <user>@<class-host>
```

**Jump host and config.** `ssh -J root@192.168.14.1 <user>@<inner-host>` reaches a device behind the router. Put the repeatable version in `~/.ssh/config`:

```text
Host pod
    HostName 192.168.14.1
    User root
    LocalForward 1883 192.168.14.1:1883
    ServerAliveInterval 30
```

**Harden the router's SSH.** Keys only, no root password login, and no forwarding to arbitrary destinations:

```text
PermitRootLogin prohibit-password
PasswordAuthentication no
AllowTcpForwarding yes
GatewayPorts no
PermitOpen 192.168.14.1:1883
```

Restart the SSH service after editing `/etc/ssh/sshd_config` and keep a second session open until the new one works.

> **Telnet is the warning, not the tool.** Telnet sends everything - including passwords - in plaintext. Use SSH. A local forward binds to `localhost` by default; `-g` or `GatewayPorts` opens it to other machines, which is usually the opposite of what you want.

<a id="packet-capture-without-a-second-wifi-card"></a>
### 📌 Packet capture without a second Wi-Fi card

**The room has one Wi-Fi adapter per laptop, usually on Windows, and no monitor mode.** That is fine: you do not need to see the air in order to read the traffic. Capture at a point the packets *must* cross, copy the dump, and read it afterwards.

| Where you capture | How | Good for |
|---|---|---|
| **The OpenWrt router** (default) | `ssh root@<router>`, `tcpdump -i br-lan -w /tmp/x.pcap '<filter>'`, then `scp` the file | Everything that crosses the router: ARP, DHCP, DNS, NAT, MQTT |
| **An ESP32 as a transparent tap** | [`martin-ger/esp32_eth_wifi_bridge`](https://github.com/martin-ger/esp32_eth_wifi_bridge) sits in the path as an L2 bridge and streams pcap over TCP. On its console: `pcap start`; from the collector: `nc <bridge-ip> 19000 \| wireshark -k -i -` (or save to a file) | Watching all traffic without installing anything on the router. [`martin-ger/esp32_nat_router`](https://github.com/martin-ger/esp32_nat_router) has the same PCAP feature |
| **Your own laptop** | Wireshark / `tcpdump` on your normal interface | Only *your* traffic - see the caveat below |

**Why sniffing from the laptop does not work.** On managed Wi-Fi your adapter receives frames addressed to *you* (plus broadcast and multicast). Another station's unicast traffic never reaches your card - promiscuous mode cannot help, because the access point does not forward it to you. Seeing it requires **monitor mode**, which on Windows means a specific adapter *and* driver, and usually a second radio anyway. This course does not assume either.

**Always two steps:** capture on the device → copy the file → open it. Do not build a lab step around streaming into a GUI, especially not on Windows.

```bash
# On the router: capture (stop with Ctrl-C)
tcpdump -i br-lan -s 0 -w /tmp/lan.pcap 'arp or udp port 67 or udp port 68 or udp port 53 or tcp port 1883'

# From your laptop: copy it over and open it
scp root@192.168.14.1:/tmp/lan.pcap .
wireshark lan.pcap            # or: tshark -r lan.pcap -V | less
```

**If Wireshark is not installed** (or you cannot install software), `tcpdump -A` prints the packets as text - enough to prove a DORA exchange or an ARP request/reply, in any SSH client:

```bash
ssh root@192.168.14.1 "tcpdump -i br-lan -A -c 20 'arp'"
ssh root@192.168.14.1 "tcpdump -r /tmp/lan.pcap -A 'udp port 67 or udp port 68'"
```

**`tshark` is not an OpenWrt package.** It is a full Wireshark build with heavy dependencies, so the router captures with `tcpdump` and the analysis runs on your laptop (`wireshark`, `tshark -r`, or `tcpdump -r … -A` anywhere).

**Live pipe (optional demo, not the lab path).** OpenWrt's docs show streaming a capture straight into Wireshark:

```bash
ssh root@192.168.14.1 tcpdump -i br-lan -U -s0 -w - 'not port 22' | wireshark -k -i -
```

It needs Wireshark on the laptop and a stable link; the two-step - capture, copy, read - is what survives Windows and flaky Wi-Fi.

**ESP-NOW is its own case.** Unencrypted ESP-NOW frames *can* be captured by an ESP32 in promiscuous mode: [`sp4rkie/ultra-espnow-sniff`](https://github.com/sp4rkie/ultra-espnow-sniff) streams them as ordinary pcap over UART or Ethernet. Expect a few percent of frames to be missed depending on where the observer sits - one sniffer cannot tell a broken link from a badly placed observer (Module 5).

**What to capture for which module**

| Module | Capture | What it shows |
|---|---|---|
| 1 | `tcp port 1883` | MQTT publish/subscribe, the header overhead |
| 2 | `arp`, `udp port 67 or 68`, `udp port 53`, `tcp port 1883` | ARP resolution, DHCP DORA, DNS, MQTT on the LAN |
| 3 | `-i nebula1` (or `-i tun0`) | overlay traffic inside the tunnel, and its encapsulation outside |
| 4 | `tcp port 1883` | QoS bits, retained message, Last Will |
| 5 | ESP32 sniffer | ESP-NOW frames on the air |

<a id="extroot-on-the-pod-router"></a>
### 📌 Extroot: put the root filesystem on the USB stick

**Storage: 16 MB of flash.** `tcpdump` and Mosquitto fit as small package installs (Module 2 installs both). For anything bigger - Nebula, MicroPython - move the root filesystem to a **USB stick** (the routers have one USB 2.0 port). The class hands out a **> 4 GB stick and a mini USB hub**, so the stick and a USB-tethered phone can share that one port. Label the stick with the router ID; it is part of the router, not a spare.

**Class path.** Run [`openwrt-extroot-setup.sh`](../resources/openwrt-extroot-setup.sh) on the router: it partitions and formats the stick, copies the overlay, writes the fstab entry, and reboots. The manual sequence below is the equivalent, for reading or recovery; do not pre-format the stick if you use the script.

```bash
# on the router, once, with the stick plugged in
apk update
apk add block-mount kmod-fs-ext4 kmod-usb-storage e2fsprogs
# If the stick does not show up at all, the USB controller module is missing too:
#   apk add kmod-usb2  (or kmod-usb-ohci), then check `logread`
# Confirm the device with `logread`, `ls /dev/sd*`, and `block info` before you touch it.
# If the stick is blank, create one Linux partition first (fdisk /dev/sda), then use /dev/sda1.
mkfs.ext4 /dev/sda1                       # only for a stick you identified and may erase
mkdir -p /mnt/sda1 && mount /dev/sda1 /mnt/sda1
cp -a /overlay/. /mnt/sda1/ && umount /mnt/sda1
block detect > /etc/config/fstab
uci show fstab                            # find the mount section for your stick
uci set fstab.@mount[0].target='/overlay' # adjust the section index if yours is not 0
uci set fstab.@mount[0].enabled='1'
uci commit fstab
reboot
# after the reboot: df -h /overlay and mount | grep overlay must show the stick
```

> **If the router does not come back after the extroot reboot, remove the stick and boot from the internal overlay.** Inspect `/etc/config/fstab`; OpenWrt failsafe can repair the config. Never delete the internal overlay before the first successful boot from the stick. The stick is not a backup: it is the live root filesystem.

> **Never commit the contents of a USB stick, and do not commit a router backup you did not read.** Document *what* you installed and *how* instead - that is the reproducible part.

<a id="nebula-bundles--the-class-ca"></a>
### 📌 Nebula bundles & the class CA

A **bundle** is the deployment unit: certificate, private key, `ca.crt`, `config.yml`, `install.sh`, `install.ps1`, `README.txt`. The installers are self-contained - a client does **not** need nebula-manager. Treat every archive and every `.key` as a credential.

```bash
# client, Linux/macOS: unpack and install (needs the nebula package)
unzip <name>-nebula-bundle.zip -d nb && sudo bash nb/install.sh
sudo bash nb/install.sh --certs-only     # after a re-sign: refresh cert/key, keep config

# client, Windows (elevated PowerShell - see the binary note below)
powershell -ExecutionPolicy Bypass -File .\install.ps1
powershell -ExecutionPolicy Bypass -File .\install.ps1 -CertsOnly

# inspect what a certificate actually says
nebula-cert print -path /etc/nebula/<name>.crt
```

**Windows: where `nebula.exe` comes from.** There is no winget or Chocolatey package. Download `nebula-windows-amd64.zip` from the [Nebula releases](https://github.com/slackhq/nebula/releases) - it contains `nebula.exe` and `nebula-cert.exe` - and put `nebula.exe` on `PATH` or in `C:\Program Files\Nebula\`; the bundle's `install.ps1` searches exactly those two places. It installs into `C:\ProgramData\nebula`, rewrites the `/etc/nebula` paths in `config.yml` to that directory, runs `nebula -test`, and registers the service. Manual equivalent, if you want to see each step:

```powershell
nebula.exe -test -config C:\ProgramData\nebula\config.yml
nebula.exe -service install -config C:\ProgramData\nebula\config.yml
nebula.exe -service start
```

`-config` must be an **absolute** path, and so must every path inside `config.yml` - the Linux bundle copied unchanged will not work, which is exactly what `install.ps1` is for.

On **OpenWrt** the installer does not apply (no systemd): `mkdir -p /etc/nebula` first (no package creates it), copy `<name>.crt`, `<name>.key`, `ca.crt` and `config.yml` into it, `chmod 600` the key, and run the static binary - the full recipe is in [Module 3](./03-overlay-and-mesh-networks.md).

**The instructor side (the class CA).** All of this runs as a normal user; only the lighthouse's `/etc/nebula` needs sudo. The class uses an instructor-owned CA workspace outside Git; the concrete paths and names stay with the CA.

```bash
# The class uses an instructor-owned CA workspace; do not create a second CA.
./nebula-manager sign --name <pod-router> --ip <pod-overlay-ip> \
  --groups <pod-group> --cert-dir <ca-dir>
./nebula-manager cert list --cert-dir <ca-dir>            # expiry, groups, addresses
./nebula-manager cert bundle <pod-router> --policy <pod-policy> --out <bundle-dir>
./nebula-manager fleet croc --select name:<pod-router-glob> --policy <pod-policy>
./nebula-manager cert resign-all --yes                    # after a CA rotation
```

The CA **key** never leaves the instructor's machine; only `ca.crt` and the signed node certificates travel. Back up the CA workspace - losing the CA key means re-issuing the whole mesh.

**Class overlay layout (proposal).** The exact address is in each bundle. This is a proposal to confirm against the class CA, not a second address authority.

| Role | Overlay address | Group | Notes |
|---|---|---|---|
| Lighthouse | `<lighthouse-ip>` | `<lighthouse-group>` | Directory only; public endpoint kept with the CA |
| Pod routers | `<pod-range>` | `<pod-group>` | One per pod; the per-pod group is the firewall selector |
| Admin host | `<admin-ip>` | `<admin-group>` | Admin-only |
| Service hosts | `<service-range>` | `<admin-group>` + per-pod rules | One Node-RED set per host |
| Optional laptops | `<laptop-range>` | `<pod-group>` | No role group; add the pod group only for that pod's Node-RED |

**Node-RED on the Optiplex cluster.** One container per pod, one persistent volume per pod, one class login (`admin` / `iotempire`, lab-only). Never on the router. Each service host runs up to four containers on host ports `18080–18083` (container `1880`); the concrete host/pod map is kept with the CA workspace.

**MQTT path through the overlay.** The router brokers; the Optiplex runs Node-RED. The router is the default gateway for the pod LAN; a direct laptop join is a stretch.

| Hop | Address / rule |
|---|---|
| Pod broker on the LAN | `192.168.14.1:1883` |
| Pod broker on the overlay | router overlay address `:1883` |
| Node-RED UI | `http://<service-host>.<mesh-domain>:<port>` (or overlay IP) |
| Service → pod broker | allow the broker port from the service range on the router |
| Pod LAN → Node-RED | allow each per-pod group only on its assigned port on the service host |
| Admin → network | allow the admin group for administration; no pod rules |
| Node-RED MQTT | subscribe `pod<NN>/#`; publish `pod<NN>/<device>/set` |

<a id="protocol-port-table"></a>
### 📌 Protocol and port table

The full list, including the legacy protocols the module handbook names. The lab uses only the first block; the rest is there so the layer and the security posture have a home.

| Protocol | Port / transport | OSI | Security / note |
|---|---|---|---|
| DNS | 53 UDP/TCP | 7 | plaintext; DoT/DoH encrypt it |
| DHCP | 67/68 UDP | 7 | plaintext, LAN only |
| NTP | 123 UDP | 7 | plaintext; NTS exists |
| HTTP | 80 TCP | 7 | plaintext |
| HTTPS | 443 TCP | 7 | TLS |
| SSH | 22 TCP | 7 (5/6 via encryption) | encrypted; also your tunnel tool (Module 2) |
| Telnet | 23 TCP | 7 | plaintext - do not use |
| MQTT | 1883 TCP / 8883 TLS | 7 | TLS optional; **the class broker is 1883 without TLS** |
| CoAP | 5683 UDP / 5684 DTLS | 7 | DTLS/OSCORE |
| Modbus TCP | 502 TCP | 7 | no security |
| OPC-UA | 4840 TCP | 7 | security built in |
| SMTP | 25/587 TCP | 7 | STARTTLS/TLS; legacy mail |
| POP3 | 110 TCP | 7 | STARTTLS/TLS; legacy mail |
| FTP | 20/21 TCP | 7 | plaintext; SFTP/FTPS are the alternatives |
| SNMP | 161/162 UDP | 7 | v3 adds security |
| TFTP | 69 UDP | 7 | no security; trivial file transfer |
| Chatto (class chat) | 4000 TCP | 7 | application protocol over HTTP; reachable only through the overlay |

Every one of these is a TCP/IP **Application**-layer protocol; the transport column shows what it sits on. "Application layer" says nothing about whether it is encrypted.

### 📌 Fieldbuses in modern robot stacks

Where a fieldbus meets the world this class lives in: a real-time bus on one side, Linux and middleware on the other. Both are open enough to read, and both show the same seam Module 6 draws between the bus and the thing that publishes.

- [ethercat_driver_ros2](https://github.com/ICube-Robotics/ethercat_driver_ros2) - a `ros2_control` hardware interface over the IgH EtherCAT master (CiA 402 drives). The [workshop tutorial](https://icube-robotics.github.io/ecat_ros2_workshop/tutorials/ethercat_tutorial) walks a SCARA from YAML to a running drive. Read it for one thing: which layer owns the cycle time.
- [ODrive - CAN protocol](https://docs.odriverobotics.com/v/latest/manual/can-protocol.html) - a hobby-to-industrial motor controller that speaks CAN with a fixed 8-byte frame and a node id in the arbitration field. The cheapest way to see why a servo bus is *not* a socket.
- Both listings verified 2026-12-11.

<a id="mqtt-command-cheat-sheet"></a>
### 📌 MQTT Command Cheat Sheet
| Command                      | Example                                      | Purpose                                  |
|------------------------------|-----------------------------------------------|------------------------------------------|
| `mosquitto_pub`              | `mosquitto_pub -t "temp" -m "22.5" -h 192.168.1.100` | Publish test message                      |
| `mosquitto_sub`              | `mosquitto_sub -t "#" -h localhost`         | Subscribe to all topics                  |
| `mosquitto_sub` RTT logger   | `mosquitto_sub -t "iot/rt" -h localhost --retained | Measure latency                         |

### 📌 Power Measurement Cheat Sheet
| Tool             | Command / Setup                           | Purpose                                  |
|------------------|-------------------------------------------|------------------------------------------|
| USB meter        | Record CSV (*power_profile.csv*): `time,current_mA` | Baseline current draw                     |
| Serial Monitor   | `Serial.print(digitalRead(3V3))`          | Quick sanity check                       |
| Multimeter shunt | Attach to GND rail on Pi (yellow wire)  | Accurate deep sleep µA measurement        |

<a id="opc-ua-quick-nodes-optional"></a>
### 📌 OPC-UA Quick Nodes *(optional)*
| Node Type                   | Example Path / ID          | Purpose                        |
|-----------------------------|----------------------------|--------------------------------|
| Variable                | `ns=3;i=1008`                     | Simple temp reading              |
| Method Call             | `ns=3;i=2001`                     | Remote procedure invoke          |
| Object                  | `ns=2;i=58880`                     | A folder holding variables       |

*Use [UA Expert](https://www.unified-automation.com/products/development-tools/uaexpert.html) to explore.*

### 📌 Modbus Address Map (Simplified) *(optional)*
| Description               | Address Range       | Example Usage          |
|---------------------------|--------------------|-----------------------|
| Coils/Discrete Outputs    | 0x0000–0xFFFF    | On/Off states         |
| Discrete Inputs            | 0x1000–0x1FFF    | Door sensors           |
| Holding Registers           | 0x2000–0x2FFF    | Temperature x10       |
| Input Registers             | 0x3000–0x3FFF    | Analog sensor readings  |

<a id="ecosystem-map"></a>
### 📌 Ecosystem map: firmware, hubs, and code (verified 2026-12-05)

Firmware frameworks, hubs, and code are different layers, not competitors. A node can run IoTempower, ESPHome, or Tasmota and still publish to the same Mosquitto broker; Home Assistant, openHAB, or FHEM can sit above it. The fleet discipline - identity, declarative config, OTA, rollback, drift - is the same in all of them.

| Tool | Layer | License | What it generates or gives you | Use it when |
|---|---|---|---|---|
| [IoTempower](https://github.com/iotempire/iotempower) | firmware framework + fleet | MIT | Generates the PlatformIO runtime and the device wiring from `setup.cpp`; one `deploy` for serial or OTA | custom nodes, a Linux host, a fleet of your own definitions |
| [ESPHome](https://esphome.io/) | firmware framework (YAML) | GPLv3 for the C++ runtime, MIT for the Python tooling | Compiles firmware from YAML; native Home Assistant API; OTA | declarative nodes, a Home Assistant home |
| [Tasmota](https://tasmota.github.io/docs/) | flash-and-configure firmware | GPLv3 | A fixed firmware configured by web UI, MQTT, rules, or the Berry interpreter; OTA | make a device smart without writing firmware |
| [Home Assistant](https://www.home-assistant.io/) | hub, UI, automation | Apache-2.0 | MQTT discovery, entities, dashboards, automations | integrate and automate; not firmware |
| [openHAB](https://www.openhab.org/) | hub, UI, automation | EPL-2.0 | A Java-based hub with bindings and rules | the enterprise/Java alternative to Home Assistant |
| [FHEM](https://fhem.de/) | hub, automation | GPL | A long-running Perl-based home server | older German installations |
| [Arduino / PlatformIO](https://platformio.org/) | code | - | You write the firmware; maximum control | custom boards (for example the ESP32-C6), LLM-generated code |

- **Tasmota v16.0.0** (2026-10-16) ships an ESP32-C6 binary (`tasmota32c6.bin`) and Berry in every `tasmota32` build. A M5StickS3 is not a plug-and-play Tasmota target: the display and the PMIC are not supported. Use a Sonoff plug or a plain ESP32 for a Tasmota demo. Tasmota is a separate firmware, not an IoTempower flash target; it is here as a contrast, not an integration.
- **ESPHome** supports the ESP32-S3 and the ESP32-C6 through the ESP-IDF path; verify the board before you promise it in class. The M5Stick display and PMIC need extra configuration.
- **Home Assistant is a hub, not firmware.** It consumes MQTT topics; it does not replace the node's firmware. Node-RED is the integration and automation extension when the HA UI is not enough.
- **IoTempower has rudimentary Home Assistant plug-and-play.** Its MQTT topics can be discovered by Home Assistant; check the current IoTempower documentation before you promise a setup.
- **The overlay is what makes a home lab reachable.** A Nebula client on the home host or the pod router gives the campus a path without a port forward - the Module 3 argument applied at home.

<a id="software--library-landmarks"></a>
## 📚 Software & Library Landmarks

| Use Case               | Library / Framework                                     | Quick Link                                                                         | Typical Module                          |
|-----------------------------|-----------------------------------------------------------|-----------------------------------------------------------------------------------------|---------------------------------------------|
| MQTT Client (ESP32)         | PubSubClient ESP                     | [GitHub](https://github.com/knolleary/pubsubclient)                            | Modules 4, 5, 7, 8                         |
| LoRaWAN ESP32               | RadioHead or LoRa library              | [LoRa-Net](https://github.com/LoRa-net/LoRa)                                      | Module 5                                    |
| OPC-UA Client (ESP32)        | [open62541](https://github.com/open62541/open62541)      | [open62541](https://github.com/open62541/open62541)                              | Module 6 (optional)                                    |
| OPC-UA Python                | freeOPC-UA (UA-Expert)                | [GitHub](https://github.com/FreeOpcUa/python-opcua)                               | Module 6 (optional)                                    |
| Modbus TCP (Python)          | pymodbus                              | [Docs](https://pymodbus.readthedocs.io/)                                           | Module 6 (optional)                                    |
| ESP32 Gateway Firmware        | ESP32-MQTT-Client via Arduino Core    | [GitHub](https://github.com/espressif/arduino-esp32)                             | Modules 4–8                                  |

## 🧰 Tool gotchas

- **Pasting into a shell:** multi-line blocks with comments can execute line by line. Save the block to a file (or use a heredoc) and run the file. On Windows, use the editor's **Git Bash** profile or WSL.
- **SSH host keys after a reflash:** a reflashed router presents a new host key. Remove the old entry (`ssh-keygen -R <host>`) instead of disabling the check.
- **`apk update` first:** installs fail on a stale package list. Run `apk update` before `apk add tcpdump` or `kmod-batman-adv`.
- **Capturing on `any`:** `tcpdump -i any` can show the same packet twice (ingress and egress). Note the interface when you interpret a capture.
- **Nebula has no `nebula1`:** run it in the foreground first (`/etc/nebula/nebula -config …`) instead of with `nohup`; the error is almost always a wrong `pki.*` path, a missing lighthouse in `static_host_map`, or a key with the wrong permissions.
- **`certificate is not yet valid` / `expired`:** the node clock is wrong. Check `date` on the router (NTP) before touching certificates.
- **Overlay ping works one way:** the receiving node's firewall is blocking the Nebula UDP port (default `4242`; this class's lighthouse listens on `4545`) - outbound UDP is open by default, inbound is not.
- **Windows installer fails silently:** `install.ps1` needs an **elevated** PowerShell and `nebula.exe` on `PATH` (or in `C:\Program Files\Nebula\`). `-NoStart` isolates install problems from service problems.
- **After a re-sign:** refresh only the credentials (`install.sh --certs-only` / `install.ps1 -CertsOnly` / copy the `.crt` on the router) - do not overwrite a working config just because the certificate changed.
- **Retained MQTT messages:** a “live” test may show an old retained value. Clear retained state or publish a fresh value before you draw conclusions.
- **Throughput/latency measurements:** note the payload size, protocol, channel, and load. A single ping is not a benchmark; use `iperf3` and repeat.
- **Clock skew:** timestamps from different devices disagree. Compare durations, not absolute times, unless the clocks are synced.
- **Node-RED is not on the router.** Module 1 uses the `classroom-nodered.sh` fleet on the class host; from Module 3 the default is one Node-RED container per pod on the Optiplex cluster, with a laptop fallback. The router runs Mosquitto and, optionally, small MicroPython services (`umqtt.simple`). Access is restricted by the Nebula firewall to the service host and ports, not by broad subnets. Chatto runs the same way on `oldplex01:4000`; setup is in [`chatto-session.md`](../instructor-notes/chatto-session.md).

<a id="troubleshooting-quick-drops"></a>
## 🧰 Troubleshooting Quick Drops

| Symptom                                   | Diagnosis               | Fix                                                                              | Module         |
|-----------------------------------------------|-------------------------------|---------------------------------------------------------------------------------------|--------------------|
| ESP32 can’t `pubsub.connect()`              | Wrong broker IP/port           | Check `client.setServer()` vs. `mosquitto` running status.                            | 4, 5, 7, 8         |
| `mosquitto_sub` sees no messages              | ESP32 not publishing            | Firmware crashed; check `Serial.print()`; reboot.                                      | 4, 5              |
| Pi gateway loses WiFi every 5 min             | Router deauth drops ESP32        | Switch router to WPA2-AES; ESP32 power saving = 0 in config.h.                   | 7                  |
| RSSI jumps wildly (+/-15 dBm)                 | Multipath interference         | Move router to higher shelf; switch channels or use 5 GHz.                               | 5                  |
| LoRa messages arrive 20% packet loss          | Channel busy or ADR hysteresis  | Lora.begin(915E6); check `lora.receive(2000)` timeout.                                | 5                  |
| Battery voltage drops 10% overnight            | Deep sleep leaking 50 µA         | Comment out `Serial.begin()`; add `#ifdef DEBUG` guard.                               | 5                  |
| OPC-UA discovery fails                         | Firewall blocking 4840           | `sudo ufw allow 4840`; use open62541 debug logging.                                 | 6 (optional)                  |

## 🧑‍🏫 Reflection Questions Bank (Snippets to Spark Discussions)

Use these as portfolio prompts or in-class hook.

### Power & Battery Life
- *"If your ESP32 consumes 8 mA in light sleep and 100 mA awake every 15 min, how long does a 500 mAh coin cell last? (≈100 days)"*

- *"What’s more painful: hunting for 1 µA leaks or waiting for firmware flashes? What’s the bigger impact on time schedule?"*

### Gateway Design
- *"Your gateway lost WiFi every 30 mins - switch to *USB WiFi dongle* or move router? What’s the lowest-effort fix?"*

### Industrial Protocols (Module 6, optional)
- *"Would you rewrite factory code if OPC-UA adds 10 JSON fields? How does JSON compare to Tag encoded as 32-bit int?"*

## 💡 Tips from Students & Instructors (Pull-Requests Welcome)

- From CS Student #23: "I added `setCpuFrequencyMhz(80)` to `setup()` in sleep-heavy firmware - dropped active current 60 mA → 25 mA. Portfolio entry: *‘Power hack cheatsheet’* guide."

- From Prof #3: "Keep 2 *batteries* per lab: fresh coin cell and reused 2000 mAh LiPo for comparison. Lesson: students never touch the LiPo due to fear of fire - bring a 5 V USB power probe instead."

<a id="instructor-hints"></a>
## 🧑‍🏫 Instructor hints

**Before the first studio.** Label every router and node, record which router is the lab uplink, and keep one known-good Ethernet cable and one known-good M5Stack. Test the local Mosquitto broker on the gateway and the `classroom-nodered.sh` fleet for the Master Class; from Module 3, students use the Node-RED containers on the Optiplex cluster, with a laptop fallback. Node-RED does not run on the router. If you run the optional B.A.T.M.A.N. showcase, pre-check that the routers have `kmod-batman-adv` and a common Wi-Fi channel.

**Nebula in one session - bundles, not ceremonies.** Use the instructor-owned CA workspace outside Git and sign **one certificate per pod** for its router, with the pod's own group, plus laptop certs for the students who have admin rights on their own machine. The per-pod group is the firewall selector: the service host allows only that pod group on the pod's port. Generate the bundles with the shared pod policy and hand out **one croc code per pod**, with the lighthouse already in `static_host_map`; the [bundles chapter](https://github.com/iotempire/nebula-manager/blob/main/docs/bundles.md) is the reference. Two things to prepare: (1) the router path needs a **static `nebula` binary** matching MIPS/ARM - pre-download the right release and keep it on a USB stick or an HTTP folder, because 16 MB of flash will not take a package install; (2) a **re-sign drill** for the pod that loses its key (`cert resign-all` or a single `sign`, then `--certs-only`) - it is a five-minute lesson in why the key *is* the credential. Never put the CA key on a shared drive, and delete the student bundles from the instructor host at the end of the day.

**Pods and checkpoints.** Form Task Pods of two or three on Day 1 (three is the default for a large cohort). The checkpoint schedule, the 2-pod practice round, and the video alternative are defined in the [syllabus](../syllabus.md#how-module-points-are-earned-portfolio-evidence-and-checkpoints); run the slots from there. Treat checkpoints as feedback on the portfolio evidence, not as task-completion audits, and keep them a short conversation rather than a presentation rehearsal.

**Studio rhythm.** Open with the challenge brief, then the rounds. Fold the theory into the work: each round has a short **Theory you need** box read only when the task needs it, and ends with a short **discussion** with one person at the nearest pod. Call it a discussion, not a gate: the round table names the learning goal and theory box it checks, and the question asks for understanding, not task completion. There is no separate pod-study block and no scheduled whole-pod hand-off; the exchange is ad hoc and one-to-one. If a box is not enough, allow a **study break**: read the source, then explain it to one person. Protect the break, and close with the optional short **harvest** if it fits - never a quiz. Resist the urge to lecture the concept a second time; let the task surface the gap. Module 2 was the first module in this class with the new rhythm; Modules 2–7 now use it. Module 1 remains the exception because its Master Class opening is the course introduction, not a pod-study block to migrate mechanically.

**Network safety.** Keep every experiment inside the isolated lab router network. Never plug a rogue DHCP server into the campus network. Before any mesh/overlay lab, agree on team IDs, channels, and address ranges; write them on the board.

**Packet capture in the room.** Assume **one Wi-Fi adapter per laptop and no monitor mode**: a laptop cannot see another station's unicast traffic, and Windows rarely supports monitor mode at all. Prepare capture *points*, not sniffers: (a) `tcpdump` on the router - install it from the OpenWrt package feed (Module 2 does), and `br-lan` covers the LAN; (b) one ESP32 running [`martin-ger/esp32_eth_wifi_bridge`](https://github.com/martin-ger/esp32_eth_wifi_bridge) as a transparent tap that streams pcap over TCP port 19000 (`pcap start`); and (c) one recorded dump per module (`module01.pcap`, `module02.pcap`, …) for pods whose hardware or laptop cannot capture that day. Open every dump yourself before handing it out, and say out loud that analyzing a provided dump is full evidence. Hand out the **USB sticks and mini hubs for extroot** in Module 2 - Nebula does not fit into 16 MB of flash - and walk through the [extroot recipe](#extroot-on-the-pod-router) with the first pod that hits it; Module 3 then verifies `/overlay` instead of discovering the problem.

**Bus and fieldbus coverage.** Low-level buses (UART, I²C, SPI, OneWire) belong to the Sensors & Actuators and Microcontroller Programming courses. Industrial fieldbuses (RS-485/Modbus, CAN, Profinet, TSN) are covered in [Module 6](../modules/06-industrial-protocols-and-bridging.md), including the ISO/OSI mapping and the bus comparison table. Do not duplicate the bus survey in Module 2; revisit it in Module 7/8 only if the project wiring needs it.

**Module 6 (fieldbuses) - keep it short.** One video, one discussion, the RS-485/Modbus demo if the hardware is there, and the EtherCAT guest slot. The OSI/bus tables are reference; do not turn this into an industrial lab. A guest lecturer with the test device upstairs is a strong optional slot, not a dependency.

**Stories.** The stories in the modules are deliberately separate case studies. Keep new examples consistent with the [story canon](#story-canon-the-recurring-cast), and make a story concrete enough to pitch in a minute: one named person, one place, one moment of pain, something at stake.

**Demo day.** Open the room early: teams set up their demos and stand at a short open fair while the room fills. The final P slot is 180 minutes, so eight teams at 15 + 4-5 minutes consume 152-160 minutes and leave almost no separate fair slot; seven teams leave roughly 35-45 minutes. Decide on the day, from timing and practice performance, whether to run an opening fair plus linear pitches or a double fair (opening and closing). Ask every Project Team for a fallback recording of the live flow, and remember that after a good live pitch a short group artefact cut from the final-day recording is enough. Run the fault injection yourself (pull an intermediate router, unplug a node, restart the broker) and let the team explain the recovery. The rubric lives only in the syllabus.

**Slides (optional).** Module 1's opening is presented from the plain-Markdown deck [`slides/01-introduction.md`](../slides/01-introduction.md); render it with [`slides/render-slides.sh`](../slides/render-slides.sh) (pandoc + Typst → 16:9 PDF, `---` separates slides, `<!-- note -->` is a speaker hint that is dropped from the PDF). For further sessions, keep the same format: plain Markdown, no notebook runtime and no browser-only presentation tool.

<a id="story-craft-is-it-concrete-enough"></a>
## ✍️ Story craft: is it concrete enough?

Hitting the right level of abstraction is genuinely difficult. The balance between *too abstract* ("a network for a factory") and *too precise* (an already-finished specification) **is** the skill. The test: a story is concrete enough when it is **pitchable** (you can pitch it in a minute) and/or **playable** (it could carry a short film or a stage scene) - one named person, one place, one moment of pain, and something at stake.

<a id="story-canon-the-recurring-cast"></a>
## 📖 Story canon: the recurring cast

The module stories share a small cast of named (fictional) organizations and people. New material should stay consistent with them - the stories are deliberately kept as separate case studies.

| Module(s) | Organization | People | Place |
|---|---|---|---|
| 1, 2, 7, 8, 9 | **Stadtwerke Gütersloh** - municipal utility / district heating | **Petra Sommer** (network operations), **Malik Yilmaz** (field engineer) | Gütersloh |
| 3, 5, 8 | **Lumenwerk Gütersloh GmbH** - interactive light installations | **Mara Voss** (creative director), **Jonas Feld** (embedded technician) | Gütersloh |
| 4, 8 | **Frachtflow** - logistics startup / warehouse | **Nils Bergmann** (lead developer), **Rosa Klein** (operations) | Gütersloh |
| 5, 8 | **Klimapark GmbH** - greenhouse / urban-farming startup | **Dr. Elif Kaya** (agronomist), **Tobias Kern** (operations) | Gütersloh |
| 6 | **Brinkmann Maschinenbau GmbH** - special-purpose machines | **Hendrik Brinkmann** (workshop lead), **Sofia Roth** (automation engineer) | Bielefeld / Gütersloh |
| 6 | **Röstwerk Gütersloh** - automated coffee-roasting micro-factory (startup) | **Meike Brandt** (hardware and firmware) | Gütersloh |
| 1 | **Cirrus Cloud Systems** - the vendor pitching a cloud-only stack | n/a | n/a |

> Cross-course consistency: Wittkamp, Frachtflow, and the local-first theme also appear in the Databases and Sensors/Actuators courses. Reuse the names, but keep each course's story self-contained.

<a id="extended-reading"></a>
## 📚 Extended reading

- **Architecture and layering:** [RFC 1958](https://www.rfc-editor.org/rfc/rfc1958) · [RFC 3439 §3](https://www.rfc-editor.org/rfc/rfc3439#section-3) · [Wikipedia: OSI model](https://en.wikipedia.org/wiki/OSI_model)
- **TCP/IP and routing:** [RFC 1918](https://www.rfc-editor.org/rfc/rfc1918) · [RFC 2131](https://www.rfc-editor.org/rfc/rfc2131) · [RFC 3022](https://www.rfc-editor.org/rfc/rfc3022) · [Practical Networking](https://www.practicalnetworking.net/)
- **Overlay and services:** [Nebula](https://nebula.defined.net/docs/) · [Node-RED](https://nodered.org/docs/) · [OpenWrt firewall](https://openwrt.org/docs/guide-user/firewall/firewall_configuration). Yggdrasil is deferred to a later class; [OpenWrt batman-adv](https://openwrt.org/docs/guide-user/network/wifi/mesh/batman) is an optional showcase.
- **Overlay, lecture style:** [Tailscale - How it works](https://tailscale.com/blog/how-tailscale-works) · [NetBird - Networks](https://docs.netbird.io/manage/networks) · [WireGuard paper](https://www.wireguard.com/papers/wireguard.pdf) · [MIT 6.857 - Security analysis of WireGuard](https://courses.csail.mit.edu/6.857/2018/project/He-Xu-Xu-WireGuard.pdf). Verified 2026-12-01; read the Tailscale text first.
- **Visual explainers:** [How DNS Works](https://howdns.works/) (comic) · [Julia Evans' zines](https://wizardzines.com/) - short, visual, and honest about what is hard.
- **Messaging:** [MQTT 5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/mqtt-v5.0.html) · [HiveMQ: MQTT essentials](https://www.hivemq.com/mqtt-essentials/) · [Node-RED](https://nodered.org/docs/) · [paho-mqtt](https://eclipse.dev/paho/files/paho.mqtt.python/html/index.html)
- **Wireless:** [ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html) · [LoRa Alliance](https://lora-alliance.org/) · [Bluetooth LE](https://en.wikipedia.org/wiki/Bluetooth_Low_Energy)
- **Industrial:** [Modbus](https://modbus.org/) · [OPC-UA](https://opcfoundation.org/about/opc-technologies/opc-ua/) · [TSN](https://en.wikipedia.org/wiki/Time-Sensitive_Networking)
- **Fleet and method:** [IoTempower](https://github.com/iotempire/iotempower) · [Story-driven modeling](https://en.wikipedia.org/wiki/Story-driven_modeling) · [Challenge-based learning](https://en.wikipedia.org/wiki/Challenge-based_learning)
- **Quick-and-dirty prototyping with cardboard:** [This is Service Design Doing - Cardboard prototyping](https://www.thisisservicedesigndoing.com/methods/cardboard-prototyping) - cheap, fast 3D mock-ups to test a device and its story before building it; verified 2026-12-14.

## 📌 Next Steps
- Add your tricks to this page via Pull Request into your class folder.
- Contribute dataset screenshots, CSV logs, or fixed typos to the portfolio repositories.
- *Tip: Use this bank as your session ‘go-to’ sheet - annotate margins with sticky notes!*

*[Back to Workbook](../README.md)*
