# Module 7 session note - frameworks and the quickstart

> Public. Students may read this: it is the instructor's view of the same
> [Module 7](../modules/07-fleet-management-and-iotempower.md), not extra material. The decisions are
> [D32](./00-architecture-decisions.md#d32) (assessment is tool-agnostic) and
> [D36](./00-architecture-decisions.md#d36) (this session's shape). The quickstart lives in
> [Appendix B](../modules/07-fleet-management-and-iotempower.md#-appendix-b---the-quickstart-mapped-to-the-class).

State: 2026-12-14, first run, one day (P + BS + BS = 8 school hours).

## The day at a glance

The module gives ranges; the numbers in brackets are one suggestion.

| Slot | Block | Range (suggested) |
|---|---|---|
| P | Opening demo, then Task 1 demands: read + refine + mark, alone, pod, SciEbo curation | 15 (15) + 20-30 (25) + 15-25 (20) + 15-20 (15) + 10-15 (10) |
| P | Naming and layers, then the quickstart first 45-minute slot | 15-20 (15) + 45 (45) |
| BS1 | **Checkpoint 2** lane, then the second quickstart slot | 30-40 (35) + 45 (45) |
| BS1 | Task 3 matrix, pod by pod (started during Task 2) | 45-60 (50) |
| BS2 | Task 4 gap list, then the project kickoff | 40-50 (45) + 75-90 (75) |

If the quickstart eats the slot, cut the matrix to the pods' own frameworks and let the rest be
filled during the kickoff wait. Never cut the gap list: the kickoff starts from it.

## Split the roles, do not let a pod watch

There are enough boards for everyone: generic ESP32s, M5StickC Plus/Plus2, S3 and Nano C6 (node types
`esp32dev`, `m5stickc_plus`, `m5stickc_plus2`, `m5sticks3`, `m5nanoc6`). With two students, role Q and
one of E/T/M; with three, Q plus two. Role Q is the quickstart in Appendix B; E/T/M are ESPHome,
Tasmota and MicroPython, each from its own quickstart.

Say the report rule at the start: **each role gets one minute and one line** - what ran, and what the
framework wrote that you would otherwise have written. The matrix grows out of those lines.

## What to prepare the night before

- **The board support.** S3 and Nano C6 are being added for this run; the M5StickC Plus is the
  fallback and is already a node type (`m5stickc_plus`). Decide in the morning which string goes on
  the board and write it there - do not let twelve pods guess a board name.
- **One known-good install.** Run the quickstart yourself on a clean laptop the day before:
  `curl -L https://now.iotempower.us | bash -`, `iot`, `create_system_template`, one node,
  `deploy serial`, one OTA. If the installer is down, say so at the start instead of debugging it
  twelve times.
- **The SciEbo document.** Create it the night before, open it on the projector at the start of Task 1,
  and put the link in the LMS and the room chat. Sections: one per pod, then "twelve demands", then
  "matrix". Test multi-user editing from two accounts in the morning - if it fails, announce the
  fallback (one owner, everyone sends three lines) before the room starts editing, not after.
- **Network.** The installer and the first PlatformIO pull need the internet. If the room's Wi-Fi is
  the bottleneck, have one pod download and let the others copy, or bring the install on a USB stick.
- **Broker.** `_gateway` resolves to the pod router - the same Mosquitto from Module 2. Check that the
  router's broker is up and anonymous access still works.
- **One sensor per pod** from the box, for the pods that finish early. Not required.

## The instructor's three moves during the quickstart

1. **OTA in front of the room** on the class fleet - one node, one change, the first message after the
   reboot. Ten minutes, no slide.
2. **Internals on request** - `build/`, `devices_generated.h`, `system.conf`, the run script. Open the
   file somebody asks about, not the one you planned.
3. **History at the board** - why it was written (teaching, cost, openness, ESP8266, adoption instead
   of serial flashing, offline, gateway with services). This is the one talk of the day and it lands
   better when a student has just hit one of those problems.

The device studio is **not** today. Writing firmware for the S3 and the C6 moves to the coding
session; today's artefact is a node that runs through the framework, not a sensor of your own.

## The demands a class usually produces

The module gives two model rows and asks the class to derive the rest. If a pod stalls, these are the
demands previous groups landed on and the references they accepted - offer a reference, not a finished list.

| Demand | Reference |
|---|---|
| flash many boards without a cable | `deploy` over the air; ESPHome OTA; Tasmota web update |
| one file per node, not one image per node | `setup.cpp` and `node.conf`; an ESPHome YAML |
| a stable, unique identity per node | the node name on the broker; ESP-NOW MAC; Modbus slave id |
| know what is running where | an inventory; `$SYS/broker/clients`; a discovery topic |
| change one value on thirty nodes | a threshold in `node.conf`, one deploy |
| roll back a bad change | the last known-good definition, redeployed |
| keep secrets out of git | `system.conf` outside the repo; a git-ignored `secrets.h` |
| work without internet | the local broker from Module 2; local DNS |
| see it without writing a UI | a Node-RED dashboard; Home Assistant |
| test before the fleet | a canary node |
| notice a node that went quiet | LWT on a status topic; `$SYS/broker/clients`; a stale-flag in the dashboard |
| integrate a device you did not build | the 1998 Modbus meter from Module 6; a vendor gateway |
| survive a handover | a README that gets node thirty-one running; a changelog |
| answer "which version was that?" | a firmware version in the telemetry; a release tag |
| cost and license | MIT against GPLv3; a €6 board against a €600 controller |

## What to listen for

- A demands list that is all "easy flashing" is a list about the laptop, not about a fleet. Ask what
  happens at thirty nodes.
- A pod that says "Tasmota has no OTA" has not looked; a pod that says "Tasmota has OTA but you flash
  it once by cable and then it is a web UI" has.
- The best matrix cells cite a command or a broker message, not a feature table from a vendor page.
- If a pod says "an agent could do all of this", ask which of the twelve demands needs a contract
  across nodes rather than a sketch - that is the whole point of the day.
- If a pod finishes the quickstart in twenty minutes, it is time for the agent prompt in Appendix C,
  not for the next task.

## After the run

Record in the [TODO](./TODO.md): which board strings worked, how long the install and the first
compile really took per pod, which framework the pods found easiest and hardest, and whether the gap
lists gave the kickoff enough to work with.
