# Module 5 session note - the theory block

> For the theory half of [Module 5](../modules/05-wireless-technologies-and-espnow.md) (Task 1). The
> practice half has its own card in [`modules/module5-lab/`](../modules/module5-lab/README.md); the
> decisions behind both are [D30](./00-architecture-decisions.md#d30) and
> [D31](./00-architecture-decisions.md#d31).

State: 2026-12-03, first run, taught Fri 2026-12-04 (BS + BS).

## Why the bar sits after Task 1

The DRAFT BOUNDARY marks where the settled material ends; the experimental bar marks where the format
changes. Both after Task 1 is the honest place: the theory is as planned as the rest of the class, the
hands-on half is a first run. Do not move the bar back up - it read like a warning about the whole day.

## What can go wrong in Task 1

**The ask-the-prof hour is the same day.** The 30-minute blackboard hour
([announcement](./announcement-ask-the-prof.md)) comes out of this block. If it runs full, reduce the
screening to the link-budget section of #112 and skip #172. Protect the computation and the four
answers.

**Fifteen pods streaming.** If every pod plays the videos on its own laptop, 15 YouTube streams fight
the campus Wi-Fi. Play once on the projector, or pre-download. Per-pod only at 480p, started before
the lecture.

**Speed and subtitles.** 1.5x, not 2x - the numbers are too dense. German auto-translate needs
auto-captions; check the gear menu before the room fills. If the translation is missing, play without
and say the English terms once: dBm, duty cycle, spreading factor, link budget.

**2017 videos.** The hardware in #172 is an ESP8266 and the prices in #112 are 2017. Say so, then say
the physics has not moved - otherwise a student spends the video shopping.

**Keywords, not transcription.** Give the shape twice: one word per idea, no sentences. The one-minute
window is for the log, not for prose.

**The sign of the sensitivity.** Most computation errors are the missing sign: `S = -137 dBm`, so
subtracting it adds. A margin around 20 dB means the sign was lost.

**dBm plus dB.** The other common error is adding dBm to dBm. Say the rule once at the board:
`dBm + dB = dBm`, `dBm - dBm = dB`. The margin is a dB.

**14 dBm conducted vs ERP.** The sheet says "the usual ceiling"; the EU limit is usually written as
14 dBm ERP, which already contains a dipole's 2.15 dBi. 14 dBm conducted into a quarter-wave is about
that ceiling. A board claiming 20 dBm changes the sub-band and the duty cycle - "check your board and
sub-band" is not decoration.

**The 1,400 km result.** Someone will call the exercise broken. It is the point: free space ignores
obstructions and antenna height. Ask for the missing term, do not "correct" the arithmetic. The honest
2-15 km assumes a gateway with height.

**LoRaWAN is not LoRa.** 2-15 km is a LoRaWAN figure with a gateway; a board at 1.5 m in the room is
far less. Do not let "LoRa is useless" become the takeaway - the trade-off is the lesson.

**The numbers line is typical.** Wi-Fi 30-50 m is a room, LoRa 2-15 km is a gateway. Say "typical" out
loud so nobody treats them as guarantees.

**Order of sacrifice.** Protect, in this order: the computation, the four answers, #112's link-budget
section, #172's measurements. Disposable: #112's TTN gateway registration and #172's IDE setup.

## If the room is cold

Draw the budget as one bar on the board: carve out the terms, then let the free-space ruler run off
the edge. Thirty seconds of drawing restarts the questions better than repeating the video.

## The USB-CDC trap (observed 2026-12-03)

On the bench machine (`ulno-zbook`), an upload over the S3's built-in USB-JTAG left the board in
download mode: the device stayed `303a:1001` and no sketch - not even one that only printed to
`Serial` - produced output. esptool's "hard resetting via RTS pin" does not start the application on
this board; it resets into the ROM, and so does `esptool.py run` (both tested 2026-12-03). **A power cycle
is the way out:** on this unit the power button switches off on a **double tap**, not a long press;
then a short press (or replugging the USB cable) switches it on. The blinking green LED is the
download state (it is also the charge indicator, so the screen is the reliable signal: dark =
download, `booting` = running). Before debugging any sketch, power-cycle and reopen the monitor; the
sketches print `[boot]`, `[wifi]`, `[mqtt]`, `[alive]` and `[btn]`, so an empty monitor after a power
cycle is a real problem, an empty monitor straight after an upload is not.

## Handover to the practice half

- The toolchain install (`## ⚙️ Start here`) must have been started during the lecture; the download
  is the long pole.
- Two pre-flashed boards and a Plus are the fallbacks named in the bar.
- The lab card owns the practice troubleshooting; do not repeat it in the room.
