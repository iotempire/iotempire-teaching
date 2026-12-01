# Module 6 fieldbus lab - KickCAT without hardware

> Instructor reference for the `◇ Stretch - EtherCAT contrast` slot in
> [Module 6](../../modules/06-industrial-protocols-and-bridging.md). Verified on 2026-11-30
> on `oldplex01` (Debian 13, x86_64) inside a throwaway container - the host was left
> unchanged. A Raspberry Pi 4 on Raspberry Pi OS Bookworm is expected to behave the same;
> the build requirements are the ones verified below.

## What this gives you

A master and a simulated EtherCAT slave in **one process**, no root, no NIC, no hardware.
The master scans, configures and reaches `OPERATIONAL`; the process prints the PDO sizes.
That is a 10-second demonstration of the EtherCAT state machine and the CoE object
dictionary - not of microsecond determinism (see §6).

Verified output:

```text
Device: EVS-NET-01  (product 0x03b11002, revision 0x50005)
Detected 1 slave(s)
SAFE_OP reached
OPERATIONAL reached
Process data: 11 input byte(s), 11 output byte(s)
```

## 1. Requirements

- Debian 12/13 or Raspberry Pi OS Bookworm (GCC ≥ 12, CMake ≥ 3.15)
- `git cmake g++ make libtinyxml2-dev nlohmann-json3-dev libargparse-dev`
- No root at runtime, no real-time kernel, no TAP device, no libpcap

On Debian/Ubuntu:

```sh
sudo apt install -y git cmake g++ make libtinyxml2-dev nlohmann-json3-dev libargparse-dev
```

On a Pi, the same line; `build-essential` also works in place of `g++ make`.

## 2. Build

```sh
git clone --depth 1 https://github.com/leducp/KickCAT /opt/kickcat
cd /opt/kickcat
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2 --target simulated_bus
```

`simulated_bus` is the only target the demo needs. The full build also produces
`network_simulator`, `kickcat_simulation` and a pile of examples; skip them.

## 3. Run

```sh
./build/examples/master/simulated_bus/simulated_bus \
  -f simulation/slave_configs/ecat402-drive.xml
```

`-f` is required: the ESI XML describes the slave (identity, SyncManagers, PDO mapping,
object dictionary). Optional flags:

- `-t <type>` - pick a device type from a multi-device ESI
- `--dc` - run Distributed Clocks initialisation at a 1 ms cycle before going to OP

## 4. Two traps found on 2026-11-30

1. **Not every bundled ESI reaches OP.** `unit/kickcat_esi_test_basic.xml` stops at
   `Could not reach OPERATIONAL (slave state 0x02): CoE.cc:56: Error while reading SDO -
   emulated complete access`. Use `simulation/slave_configs/ecat402-drive.xml`, which
   reaches OP.
2. **`simulated_bus`, not `network_simulator`.** The latter puts the slave behind a TAP
   socket so a separate master can attach; that needs `CAP_NET_ADMIN`/root and adds nothing
   for the demo.

## 5. The 10-minute exercise

1. Run it once. Point at the line `Process data: 11 input byte(s), 11 output byte(s)`.
2. Open the ESI and change one PDO entry (add one object, or change its bit length).
3. Run again. The byte counts change - the PDO mapping is a **contract**, and the master
   reads it from the slave, not from its own code.
4. Ask: what would happen on a real bus if the master's expected size were wrong?
   (Answer: the frame layout silently shifts; that is the class's recurring failure mode.)
5. Optional: run with `--dc` and explain what the distributed clock is synchronising.

Do not claim more than this proves. There is no wire, no jitter measurement, no ESC chip,
and the distributed-clock accuracy in a laptop process is meaningless.

## 6. Preinstalling on a Raspberry Pi (15× Pi 4)

The demo is a build artefact plus one ESI file; a "preinstalled" Pi is:

```sh
useradd -m -s /bin/bash ethercat
# build as above (as that user or root), then:
cat >/usr/local/bin/kickcat-demo <<'EOF'
#!/bin/sh
exec /opt/kickcat/build/examples/master/simulated_bus/simulated_bus \
  -f /opt/kickcat/simulation/slave_configs/ecat402-drive.xml "$@"
EOF
chmod 755 /usr/local/bin/kickcat-demo
```

- **Model:** Pi 4 or 5 build in minutes; Pi 3B+ works but is slow (estimate: 25–40 min).
  Pi 2/1/Zero: run it if you must, do not build on it.
- **Architecture matters:** build on the same model and OS you ship to, or copy the binary
  between identical models. The binary is ~770 KB and links only `libtinyxml2`,
  `libstdc++`, `libc`.
- **No root, no network config:** nothing needs an interface. The Pi can be off the pod LAN
  entirely for this demo.
- **Why a Pi is a good host:** it is the e-waste the class already owns. The demo turns an
  old Pi into a fieldbus trainer, which is a better sustainability story than buying a
  coupler.

## 7. Alternatives not taken

- **ec-sim** (`archerding/ec-sim`) - presents a virtual slave to unmodified SOEM/IgH
  masters over a TAP; pre-alpha, no binaries, Linux-only, needs TAP/root. Revisit when it
  has a release.
- **acontis EC-Simulator** - commercial, based on the Beckhoff ET9300 stack; fine for a
  company, wrong for a class budget.
- **A used EK1100 + EL1008** (~€100–200) - the most honest demo of the wire. Buy it only
  if you want students to touch a real bus; KickCAT covers the state machine without it.

## 8. Cleanup

```sh
rm -rf /opt/kickcat
userdel -r ethercat   # only on a prepared Pi image
```

Nothing outside those two paths is touched; the demo installs no packages beyond the build
dependencies in §1.
