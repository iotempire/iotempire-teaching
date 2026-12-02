# Module 7 – Motors, Motion & Connectivity

[← Back to Module 6](./06-led-animation-sound-and-installations.md) | [Quick module index](./00-index.md) | [Next: Module 8 - Final Project →](./08-final-project.md)

> Now the node moves things. Servos, DC motors, and steppers each solve a different motion problem - and then the node sends one measured number to the rest of the system.

**Course placement:** Day 7 - the motors first, then the link to the system. The last block hands over to Module 8 for the project story and a first prototype. Checkpoint 2 (Modules 4–7) comes at the start of Day 8.

## 🎯 Learning Goals

This module gives you the opportunity to explore motion actuation and achieve competency in servo, DC-motor, and stepper control, driver selection, and current/torque/safety.

By the end of this module, you can:
1. Place actuators in the classical taxonomy: mechanical, thermal, optical, unconventional - and choose appropriately.
2. Control a servo by position with a 50 Hz PWM signal, and explain what changes when the same servo is modified for continuous rotation.
3. Control a brushed DC motor's speed and direction with an H-bridge and PWM.
4. Step a stepper motor precisely and explain the difference from the other two.
5. Measure motor current, recognize stall, and follow the safety rules for motor supplies and grounds.
6. Couple a sensor to a motor with a simple control logic.
7. Get one measured value off the bench - MQTT to a broker, ESP-NOW, or a small web server - and explain why the campus network is not an option.

**⬇︎ ===== DRAFT BOUNDARY - content below is a provisional draft ===== ⬇︎**

## 📖 Story - The Gate That Would Not Hold

**Brinkmann Maschinenbau GmbH** is automating a small material gate on a test rig. Workshop lead **Hendrik Brinkmann** has three candidate actuators on the bench: a hobby servo, a geared DC motor with an H-bridge, and a 28BYJ-48 stepper. The servo is easy to position but buzzes and overheats when the gate is held closed. The DC motor is strong but has no idea where the gate is. The stepper is precise but loses steps when the gate jams.

Hendrik asks the question that separates a prototype from a machine: *"What does the actuator have to do, and what does it cost in current, torque, and control complexity?"* Today you drive all three, measure running and stall current, and couple a sensor to a motor with a safe control rule.

## 🧭 How to work

You work in your Task Pod at your own pace. The four tasks below are the bench. The background you need - the actuator families, how each one works inside, and the pointers - is in [Appendix A](#appendix-a) and [Appendix B](#appendix-b); read the part you are working on, not the whole thing first.

Three families you will not drive today - fluid power, thermal, unconventional - are in the appendix too, and your instructor runs a short round-robin on them. The last block is not this module: you hand over to Module 8 and start the project story there.

**Each task ends with a short "Why this works".** That paragraph is the point: at the end of each task you should be able to explain not just *how* to control that actuator, but *what happens inside it* when you do.

## ★ Task 1 - The motor bench: servo, stepper, and the shared DC motor

**Proves:** Goals 2, 3, 4, and 5 · **Produces:** a servo at a commanded angle, a stepper that steps a known count, a DC motor that turns both ways and slows under PWM, its stall current, and every current reading you took.

Your pod has a servo and a stepper; the room shares **two DC motors**. Work through the list in order.

1. **Servo: wire it, run the example, then change the pulse.** Take the servo example that ships with your library - the sweep - wire the signal to a PWM-capable pin and the power to the separate 5 V supply (common ground), and run it. Watch: does the arm go to a position and hold it, or does the shaft keep turning and only pause near the middle of the sweep? That is how you find out which kind you have; do not open the case. Now replace the sweep with three fixed values - `write(0)`, `write(90)`, `write(180)` - and watch again. Standard servo: three angles, and you can check them with a protractor. Modified: full reverse, stop, full forward - a geared motor with its driver built in, and the cheapest thing in the room that moves. Use it while the DC motors are busy.
2. **Stepper: first light, no AI.** Run the stepper example that ships with your library or driver board. Command exactly one revolution and check it against a protractor. Then find the half-step setting in the example, run the same revolution again, and compare: more and smaller steps, smoother motion, less force per step.
3. **DC motor: book a slot.** Two units for six pods. Wire the H-bridge, drive `HIGH`/`LOW` forward and reverse, then add PWM on the pin that gates the output - labelled `ENA` or `PWMA` on the board. Block the shaft and record the stall current. While you wait, start the drawer lock (Task 3); if the queue never clears, the front rig's demonstration plus your stall-current reading is enough evidence.
4. **Measure and compare.** Servo current idle/sweeping/blocked, the stepper's warmth while holding, the DC motor's running and stall current. One sentence each on precision, speed, and control complexity.

**Why this works - the servo.** A hobby servo is a complete closed loop in a plastic case: a DC motor, a gearbox, a potentiometer on the output shaft, and a small controller. The pulse width is a **setpoint, not a power level** - the controller compares the measured angle with the commanded one and drives the motor until the error is zero. That explains all three current readings: it draws a little to hold a position, more to move, and as much as the stall current when you block it. It also explains the buzz and the heat when you command an angle past the mechanical stop: the controller keeps correcting an error it can never remove.

**And it explains the modified ones.** About half the class servos have been modified this way. Remove the mechanical stop and centre the potentiometer, and the measured angle stops changing - but you keep commanding something else. The error never reaches zero, so the controller drives the motor continuously, and the further the pulse is from centre the larger the error and the faster it spins. There is exactly one pulse where the error is zero: 1.5 ms. Same controller, same signal, same wire - only the feedback changed. That is why a "servo" can behave like a motor, and why the two are one component with two personalities.

**Why this works - the DC motor.** A brushed DC motor's speed follows the **average** voltage across its windings, so PWM at 30 % duty is roughly 30 % of the supply averaged over the period - the rotor cannot follow the switching, only the average. Direction is which way the current flows through the windings, which is exactly what the H-bridge switches. Load changes the picture: the motor generates a back-EMF proportional to its speed, so the current is `(V_supply − back-EMF) / R`. When the shaft is blocked, speed and back-EMF fall to zero and the current is limited only by the winding resistance - that is the jump you measured, and it is why the driver and the supply are sized for **stall**, not for running.

**Why this works - the stepper.** A stepper has **no feedback and does not need one to move**: the driver energizes the coils in a fixed sequence and the rotor's magnets snap to the field, one increment at a time. Full-step energizes two coils at once for more torque; half-step alternates one and two for finer resolution. Holding torque is simply current in the coils with no motion - that is where the warmth comes from. And because there is no sensor, a load that exceeds the field's torque makes the rotor slip **silently**: the steps you commanded and the steps that happened diverge, and nothing tells you. That is the gate jamming in the story.

**Log it.** Which kind of servo you had and how you told; the servo wiring and its three currents; the stepper's step sequence and measured rotation; which inputs turned the DC motor each way and what the PWM duty did to its speed, plus its stall current; and one sentence each on precision, speed, and control complexity.

## ★ Task 2 - Sensor in the loop

**Proves:** Goal 6 · **Produces:** a control rule with a dead band and a safety interlock.

Join a sensor to a motor with real control logic:

1. **Make it react.** Use a distance sensor (Module 4) to set a servo angle - a pointer or gauge driven by measured distance - or to start and stop the DC motor when an object is detected.
2. **Watch it chatter.** Hold an object right at the threshold and move it slowly. The actuator will flip on and off. That is the sensor's noise, not your code.
3. **Give it a dead band.** Use two thresholds instead of one - on at 30 cm, off at 35 cm - so small wobbles change nothing. You have just built hysteresis; that is all the word means.
4. **Add an interlock.** For example, never run the motor while a limit switch or light barrier is broken. Then test with moving objects and log the timing and any jitter.

**Why this works.** This is the whole course in miniature: a measurement with noise, a decision with a threshold, and an actuator with inertia. Hysteresis is not a software nicety - it matches the dead band to the sensor's noise, so the actuator stops chasing noise. The interlock is the difference between a prototype and a machine, and it is the same idea as the safe state in the final project.

**Log it.** The control rule, the hysteresis width, the interlock condition, and one observed failure.

## ★ Task 3 - The drawer lock: on/off actuation and its thermal limit

**Proves:** Goal 1 - placing an actuator in the taxonomy and choosing it deliberately - and it rehearses the safe state behind Goal 6. **Produces:** the current it draws, a temperature curve, and a bounded-open rule.

**Do this one.** It is the most interesting actuator in the room - and the rule you write for it is the one your project needs for an actuator limit. If you are waiting for a DC-motor slot, start here instead of idling.

The class has drawer locks: 12 V solenoids that throw a bolt when powered. They are binary, not proportional, and they get hot fast because they are not meant to stay energized.

1. **Wire it safely.** A 12 V supply and a **relay module** is enough - the contact arcs briefly and clamps the coil's switch-off spike itself, which is why a 12 V solenoid on a relay survives without extra parts. Put a diode across the coil, stripe toward the + side, if you switch with a **MOSFET** instead: a transistor turns off in microseconds and has no arc to absorb the spike, so the diode is not optional there. Never drive the lock from a GPIO pin, and never rewire it while it is energized.
2. **Measure the current it draws.** There is no label on these locks, and the current jumps to its running value as soon as the bolt moves, so do not chase a pull-versus-holding difference - take one number while it is energized. Leave the meter on for a minute and it drifts down a little as the coil warms; note that, nothing is broken.
3. **Measure the heat.** Tape the DS18B20 from Module 3 to the body, energize the lock, and record the temperature at 30 s and 60 s. **Stop at 60 seconds** - do not hold it energized longer for the test, and stop sooner if you can smell hot insulation. The smell is the limit here, not a number: if it stinks, that is your result. From the two points, estimate how long you would allow it to stay on before it is too hot to touch.
4. **Close the loop.** Write a rule that energizes the lock for a bounded time with a cooldown, and refuses a second open while the cooldown runs. That is a safe state and an actuator limit - the same test the final project asks for.

**Why this works.** A solenoid turns current into force directly: the coil's magnetic field pulls a plunger and the bolt moves. There is **no position control** - fully out or fully in - which is why a lock is a binary actuator and a servo is not. The heat is `I²R`: every ampere through the winding's resistance becomes heat, and a small coil has very little surface to shed it, so the temperature climbs with a time constant you just measured. That is what *intermittent duty* means, and why a lock left energized cooks its own insulation. It also explains the drift you saw on the meter: copper's resistance rises with temperature (about 0.4 % per °C), so the same 12 V pushes slightly less current through a warm winding. It is the same thermal argument as the Peltier in [Appendix A](#appendix-a), applied to a device you can hold.

**Log it.** The current while energized and how it drifted, the temperature at 30 s and 60 s, what the smell test said, your maximum on-time, and the rule you wrote.

**Fallbacks.** If the locks are all taken: a relay switching a lamp or a power resistor with the DS18B20 is a genuine resistive heater; a relay and an LED is a stand-in for the control logic. Say which one you used.

## ★ Task 4 - Connectivity: one number off the bench

**Proves:** Goal 7 · **Produces:** one measured value off the bench, with the route and one failure documented.

Get **one measured value off the bench** - by whichever route you like. Nothing here changes your project track, and **MQTT is the one worth the time**, because the networked track uses it.

Pick one, or try two if your pod is fast:

1. **MQTT to a public broker (recommended).** Send the stall current you just measured, or a temperature, to a public test broker - `broker.hivemq.com` or `test.mosquitto.org` - and read it back on a phone or a second board. Twenty minutes, and you have watched a value leave one device and arrive at another.
2. **ESP-NOW (optional).** Two boards, one value, no infrastructure at all. This is the class's preferred peer link for the project, and the only route that works when there is no usable network.
3. **A web server on the ESP (optional).** Serve a small page with the temperature, or let an HTTP request toggle an LED or step the motor. Optionally start an access point on the ESP and connect your phone directly - the demo that works anywhere, with no router and no internet.

**◇ Stretcher:** all three routes - MQTT, ESP-NOW, and the web server - plus one sentence on when you would choose each.

> [!WARNING]
> **The campus network is not an option.** eduroam uses WPA2-Enterprise with a server certificate; the ESP32's TLS stack and certificate size make that impractical, and the campus WLAN isolates clients, so a board cannot reach your laptop or another board even when it has joined. Use a phone hotspot, one of the class's OpenWrt routers (final project only - ask the instructor), or a peer link that needs no network. If you want to build your own bridge, [martin-ger/esp32_nat_router](https://github.com/martin-ger/esp32_nat_router) turns a spare ESP32 into a NAT router and L2 repeater.

Hendrik's gate makes the smallest honest demo: publish the gate state, then command it from a phone.

**Why this works.** The value leaves the board as bytes over a link - Wi-Fi frames for MQTT and the web server, proprietary frames for ESP-NOW - and a broker or a peer turns those bytes into something another device can act on. Over MQTT the two halves have names: you **publish** to a *topic* and others **subscribe** to it, and the topic hierarchy is just the addressing that decides who hears what. You are not adding a cloud; you are adding one hop, and the interesting part is what happens when the hop fails.

**Log it.** The route you chose, the topic or peer, the value that arrived, and one failure you observed - broker unreachable, peer missing, phone on the wrong network.

## Share - one working, one broken

Before the day turns to the project, each pod shows the room **one thing that works and one that does not** - a servo that tracks, a motor that stalls and recovers, a stepper that buzzes instead of turning, a value that arrived on a phone. Thirty seconds each, no slides. The broken half is the interesting one: it is the raw material for your reflection, and it is the same habit that made Module 6 work.

Then the last block belongs to [Module 8 - Final Project](./08-final-project.md), starting with the story.

## ✅ Suggested portfolio evidence (proofs of the learning goals)

1. Servo evidence: wiring, angle sweep, measured current (idle/sweep/stall), and whether yours was standard or continuous-rotation.
2. H-bridge notes: which input turned the motor each way, what the PWM duty did to its speed, and the measured stall current.
3. Stepper evidence: full/half-step sequence, commanded versus measured rotation.
4. Sensor→motor logic: the control rule, the hysteresis, and the safety interlock.
5. Actuator choice table: for three tasks (pointer gauge, wheel, precise dial), pick servo/DC/stepper and justify by torque, precision, and control complexity.
6. Five-family comparison: one row per family (electric, fluid, thermal, optical, unconventional) with principle, typical use, strength, limitation, and one failure mode - from the appendix reading, no hardware needed.
7. Connectivity: one measured value off the bench - the route, the topic or peer, and one thing that failed.
8. Deeper question: Why is "the motor turns" not enough information to design a supply or driver?

> [!IMPORTANT]
> Never commit secrets, credentials, or personal data. Where you did not work entirely alone, link your pod mates and sources.

<a id="appendix-a"></a>
## 📎 Appendix A - Background: the actuator families

Read the part you are working on. The three families you do not drive today are the round-robin material.

### The actuator landscape

The classical taxonomy (from the module handbook) is still the right map:

| Family | Examples | Strength | Limitation | Where you meet it here |
|---|---|---|---|---|
| Mechanical (electric) | DC motor, servo, stepper, solenoid | Precise, clean, efficient at small scale | Needs a driver; stall current; a DC motor has no position sense | Task 1, Task 3 |
| Mechanical (fluid) | Hydraulic and pneumatic cylinders, valves, pumps, fans | Very high force density; a hydraulic load can hold without power | Pump/compressor, leaks, springy pneumatics, stored pressure | Reading below; pump/valve stretcher |
| Thermal | Resistive heater, Peltier cooler | Simple, no moving parts, even heat | Slow; cooling has a COP well below 1; the hot side needs a heatsink | Task 3 (a solenoid's duty cycle) |
| Optical | LED, dimmer, blinds, electrochromic glass | Fast, precise, no wear | Nonlinear perception, heat, driver | Modules 5–6 (LEDs, dimming); shading as reading |
| Unconventional | Piezo, electrostrictive, magnetostrictive, shape memory | High force at a tiny stroke, or high frequency | Small stroke, hysteresis, high drive voltage, fatigue | Reading below; buzzer and ultrasonic transducer |

Choosing an actuator is a requirements question: how much force or torque, how fast, how precise, how often, and at what power?

Optical actuation is not only "LED on": dimming (PWM, or phase-cut for mains lamps), shading (blinds, electrochromic glass), and projection all change light deliberately. Perceived brightness is nonlinear, which is why Module 5 applies gamma.

### The three you drive

**Brushed DC motors** spin fast and are easy to drive, but give no position feedback by themselves. Speed roughly follows the average voltage; direction follows polarity. Current is the real constraint - running current is modest, stall current can be many times higher. Motors are inductive, so switching them produces voltage spikes; that is why a driver has flyback protection and a bare transistor does not. An H-bridge (TB6612, L298N) gives two direction inputs plus a PWM enable; the motor gets its own supply and the grounds are common with the MCU.

**Servos** contain a motor, a gearbox, and a feedback potentiometer - a closed-loop position device commanded by pulse width. 50 Hz PWM, about 1 ms for 0°, 1.5 ms for centre, 2 ms for 180° (typical, varies by model). They hold position while powered and resist being moved, drawing current to do it, and they can draw several hundred mA to over 1 A under load. Never command one past its mechanical range. A **continuous-rotation** version has the stop removed and the potentiometer centred: the same 1.5 ms now means *stop*, and 1.0/2.0 ms mean full reverse/forward, so the same signal becomes a speed command.

**Steppers** move in discrete steps - the 28BYJ-48 with its ULN2003 board is the class part. The driver sequences the coils, full-step or half-step, and handles the current and the flyback. A stepper has holding torque while powered (and gets warm), and its torque falls as the step rate rises. Great for dials, linear stages, valves, and camera sliders; poor for high-speed continuous spinning without a suitable driver. Without feedback it can lose steps when overloaded and never notice.

> [!WARNING]
> **Motor safety rules.** Never power a motor, servo, or pump from the MCU's pins or its 3.3 V rail. Use a motor supply sized for stall current, keep a common ground, add decoupling, and disconnect power before rewiring.

### The three you read

**Fluid power.** Hydraulics pushes incompressible oil; pneumatics pushes compressed air. Both buy force density: a small cylinder moves a heavy load slowly, and a hydraulic load can hold position with the pump off. The price is infrastructure - pump or compressor, reservoir, filtration, hoses, and valves (directional for on/off, proportional for throttling). Pneumatics is fast and cheap but springy, so intermediate positions are hard to hold; hydraulics is stiff and precise but leaks and stores energy. The bilge pump and the fuel valve from Module 4 are fluid-power components you would rather monitor than guess at. Never deadhead a pump - give it a relief path - and remember that stored pressure is dangerous after the power is off.

**Thermal.** A resistive heater turns electrical energy into heat at a coefficient of performance of 1 by definition: every watt becomes heat. A Peltier element is a heat pump - it moves heat from the cold side to the hot side, so it can cool below ambient - but its COP is typically well below 1, and the hot side needs a heatsink or it stops working. Thermal systems are slow: a thermal resistance and heat capacity give a time constant `τ = R_th · C_th`, and on/off control overshoots without hysteresis. Cooling is harder than heating because you must move heat, not create cold. The same argument explains actuator **duty cycles**: a solenoid or a holding coil is a resistive heater with poor cooling, which is why locks and servos are rated for intermittent use (Task 3).

**Unconventional.** These trade stroke for force or bandwidth. A piezo element moves only micrometres, but at high force and high frequency, driven by tens to hundreds of volts; it shows hysteresis, so position control needs feedback or charge control. The same effect in reverse is your buzzer and the ultrasonic transducer from Module 4. Magnetostrictive materials strain in a magnetic field, and shape-memory alloys change shape with temperature - strong, slow, and subject to fatigue. In all of them the drive electronics, not the actuator, dominate the design.

<a id="appendix-b"></a>
## 📎 Appendix B - Pointers and LLM prompts

**Pointers - start with these**

*Verified 2026-12-01.* These are starting points; the datasheets and your own measurements always win.

- **Servo** - [Last Minute Engineers: how a servo works and how to drive it](https://lastminuteengineers.com/servo-motor-arduino-tutorial/) (SG90, pulse widths, and the current numbers you are about to measure), plus the [Arduino Servo library reference](https://docs.arduino.cc/libraries/servo/).
- **DC motor and H-bridge** - [SparkFun TB6612FNG Hookup Guide](https://learn.sparkfun.com/tutorials/tb6612fng-hookup-guide/all): continuous versus peak current, brake versus stop, and why the standby pin exists.
- **Stepper** - [Last Minute Engineers: 28BYJ-48 with the ULN2003](https://lastminuteengineers.com/28byj48-stepper-motor-arduino-tutorial/): the coil sequence, the gear reduction, and why one phase wants about 240 mA.
- **Solenoid lock (Task 3)** - [12 V solenoid lock: fail-secure wiring](https://makerhub.my/tutorials/solenoid-lock-12v-fail-secure-arduino/) (relay or MOSFET, flyback diode, pulse then rest) and the [Arduino MOSFET guide](https://bluegrays.com/en/blog/arduino-mosfet-logic-level-irlz44n) (why 0.5–1 A is not a GPIO, and why the coil heats).
- **Connectivity** - [Random Nerd: getting started with ESP-NOW](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/), [Random Nerd: building an ESP32 web server](https://randomnerdtutorials.com/esp32-web-server-beginners-guide/), and the [public test broker](https://test.mosquitto.org/). The test broker is a community service: it may restart or run slowly, and every topic is world-readable.
- **Drivers** - the TB6612/L298N datasheets in the [resource bank](./Z-resources-bank.md#datasheets--standards-to-read-once).
- **The three families you only read** - [Hydraulic machinery](https://en.wikipedia.org/wiki/Hydraulic_machinery), [Pneumatics](https://en.wikipedia.org/wiki/Pneumatics), [Thermoelectric heat pump](https://en.wikipedia.org/wiki/Thermoelectric_heat_pump), [Piezoelectric motor](https://en.wikipedia.org/wiki/Piezoelectric_motor), [Magnetostriction](https://en.wikipedia.org/wiki/Magnetostriction), [Shape-memory alloy](https://en.wikipedia.org/wiki/Shape-memory_alloy).
- **Safety** - the [resource bank's power guidance](./Z-resources-bank.md#power--instrumentation).

**Questions to ask an LLM (then verify against your hardware)**

- "Compare a hobby servo, a brushed DC motor with an H-bridge, and a stepper for a gate that must hold position. Which would you choose and why?"
- "Explain stall current and why a driver and supply must be sized for it, not for the running current. Give me a measurement procedure."
- "Why does a motor need a flyback path, and what happens to an H-bridge without one?"
- "Explain servo pulse widths at 50 Hz and how to command an angle without blocking the loop."
- "My stepper loses steps when the load jams. What are the mechanical and electrical causes, and how would I detect a stall?"
- "When would you choose a pneumatic cylinder over a geared DC motor for a gate? Compare force, speed control, cost, and safety."
- "Why is a Peltier cooler's COP usually below 1 while a heater's is 1? What does that mean for a battery-powered enclosure?"

> Run each prompt against your own actuators, and record where the model is wrong, vague, or over-confident.

## 📚 If you want to go deeper

*Verified 2026-12-01.*

- [Last Minute Engineers: the servo in detail](https://lastminuteengineers.com/servo-motor-arduino-tutorial/) - pulse widths, the internal loop, and the current at idle, moving, and stalled.
- [SparkFun TB6612FNG Hookup Guide](https://learn.sparkfun.com/tutorials/tb6612fng-hookup-guide/all) - the driver this class uses, with braking and current limits spelled out.
- [Last Minute Engineers: the 28BYJ-48](https://lastminuteengineers.com/28byj48-stepper-motor-arduino-tutorial/) - coil sequence, gear ratio, and the full-step/half-step code.
- [Brushed DC electric motor](https://en.wikipedia.org/wiki/Brushed_DC_electric_motor) and [H-bridge](https://en.wikipedia.org/wiki/H-bridge) - the theory behind the back-EMF and the current you measured.
- [Stepper motor](https://en.wikipedia.org/wiki/Stepper_motor) - full-step, half-step, holding torque, and lost steps.
- [Hydraulic machinery](https://en.wikipedia.org/wiki/Hydraulic_machinery) and [pneumatics](https://en.wikipedia.org/wiki/Pneumatics) - force density, valves, and why compressed air is springy.
- [Thermoelectric heat pump](https://en.wikipedia.org/wiki/Thermoelectric_heat_pump) - why a Peltier moves heat instead of making cold.
- [Piezoelectric motor](https://en.wikipedia.org/wiki/Piezoelectric_motor), [magnetostriction](https://en.wikipedia.org/wiki/Magnetostriction), and [shape-memory alloy](https://en.wikipedia.org/wiki/Shape-memory_alloy) - the unconventional families.

---

[← Previous: Module 6](./06-led-animation-sound-and-installations.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md) | [Next: Module 8 - Final Project →](./08-final-project.md)
