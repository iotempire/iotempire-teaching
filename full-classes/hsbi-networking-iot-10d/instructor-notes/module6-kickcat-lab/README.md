# Module 6 fieldbus lab - KickCAT without hardware

> Instructor reference for the `◇ Stretch - EtherCAT contrast` slot in
> [Module 6](../../modules/06-industrial-protocols-and-bridging.md). Verified on 2026-11-30
> on `oldplex01` (Debian 13, x86_64) inside a throwaway container - the host was left
> unchanged. Rebuilt with `uv` + Conan on Arch on 2026-12-10; the live capture in §10 was
> verified there. The Pi plan is deferred to the next-run review in the TODO; a single Pi remains
> a valid host if one is available.

## What this gives you

A master and a simulated EtherCAT slave in **one process**, no root, no NIC, no hardware.
The master scans, configures and reaches `OPERATIONAL`; the process prints the PDO sizes.
That is a 10-second demonstration of the EtherCAT state machine and the CoE object
dictionary - not of microsecond determinism (see §6). §10 adds the two-process mode on a veth,
with a live `tcpdump` capture and no sudo.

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
- `git cmake g++ make`, plus either the three `lib*` packages below or the Conan path in §2
- No root at runtime, no real-time kernel, no TAP device, no libpcap

On Debian/Ubuntu:

```sh
sudo apt install -y git cmake g++ make libtinyxml2-dev nlohmann-json3-dev libargparse-dev
```

On a Pi, the same line; `build-essential` also works in place of `g++ make`.

Upstream installation: [KickCAT docs](https://leducp.github.io/KickCAT/get-started/installation/) -
the Conan build, the Conan package, and the `kickcat` Python wheel.

## 2. Build

Clone once:

```sh
git clone --depth 1 https://github.com/leducp/KickCAT /opt/kickcat
cd /opt/kickcat
```

**Upstream path (Conan).** On Linux/WSL2 with a C++17 compiler, CMake, and Make:

```sh
uv venv
. .venv/bin/activate
uv pip install 'conan>=2.10'
./scripts/setup_build.sh build
make -C build -j
```

Conan fetches the C++ dependencies, so the three `lib*` packages from §1 are not needed on this path.

**Verified apt + CMake path.** The one used for this note:

```sh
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
- `--dc` - run Distributed Clocks initialization at a 1 ms cycle before going to OP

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
5. Optional: run with `--dc` and explain what the distributed clock is synchronizing.

Do not claim more than this proves. There is no wire, no jitter measurement, no ESC chip,
and the distributed-clock accuracy in a laptop process is meaningless.

## 6. Preinstalling on a Raspberry Pi (15× Pi 4)

**Status 2026-12-10:** deferred to the next-run review (TODO). A single Pi remains a valid host if one is available.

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

## 9. Container, or remote access?

Short answer: **one container is enough for the demo, and no, students cannot connect to it from
their routers or Node-RED containers.** EtherCAT is Layer 2 (EtherType `0x88A4`); the Nebula overlay
is Layer 3 IP. The bus does not route, and that is the lesson.

**Why not `uv` alone?** The simulator is C++/CMake. Conan fetches the C++ dependencies, and Conan is a Python package, so `uv venv` + `uv pip install 'conan>=2.10'` covers the Python side; a C++17 compiler, CMake, and Make are still required. On Linux/WSL2 the upstream `./scripts/setup_build.sh build && make -C build -j` is a few minutes. On native Windows the compiler is the friction; WSL2 is the easy path. macOS is not documented upstream, so use the pcap or the container there rather than adapting the Linux wrappers. The `kickcat` wheel on PyPI is the master bindings, not the simulator, and it needs raw-socket capabilities (`enable_raw_access.sh`), so it is not a no-root student path. A prebuilt `simulated_bus` binary or the container below is the no-build path. The pcap is the artifact that works everywhere: download it and open it in Wireshark or `tshark`.

**One container for the demo.** `simulated_bus` is master and slave in one process, no NIC, no root.
Build it once on `oldplex01` and run it as the instructor. It is a ten-second output, not a service.

```dockerfile
FROM debian:13-slim
RUN apt-get update && apt-get install -y --no-install-recommends \
    git cmake g++ make libtinyxml2-dev nlohmann-json3-dev libargparse-dev ca-certificates \
 && rm -rf /var/lib/apt/lists/*
RUN git clone --depth 1 https://github.com/leducp/KickCAT /opt/kickcat
RUN cmake -S /opt/kickcat -B /opt/kickcat/build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build /opt/kickcat/build -j2 --target simulated_bus
WORKDIR /opt/kickcat
ENTRYPOINT ["/opt/kickcat/build/examples/master/simulated_bus/simulated_bus", "-f", "simulation/slave_configs/ecat402-drive.xml"]
```

```sh
podman build -t kickcat-demo .
podman run --rm kickcat-demo
```

The run needs no `--privileged`, no `--network host`, no ports, and no volumes. Build it once; the
image is then offline.

**Two containers do not add a wire.** The two-container version needs `network_simulator` (a TAP
device, `CAP_NET_ADMIN`) plus a separate master (SOEM/IgH) and a veth/TAP bridge. That is a
container-networking project, and it still does not give a student on a pod router a path to the bus.

**What students can use this run.** The Wireshark capture, the RealPars video, and a projected
KickCAT run. For hands-on, use the rootless capture in §10 on a Linux or WSL2 laptop; the OpenWrt
router is not a host (musl, RAM, no build toolchain).

**The blackboard line.** "EtherCAT sends one frame per cycle through every slave; each controller
copies its inputs in and its outputs out in hardware as the frame passes. There is no IP, no port,
no socket, no retransmission; the working counter is the acknowledgment, and a missing slave is a
wrong count, not a timeout."

## 10. Live capture without root (Linux/WSL2)

`simulated_bus` has no wire, and `network_simulator`'s default `tap:` mode is a shared-memory
socket - `tcpdump` cannot see it. The capture path is a **veth pair inside a throwaway user
namespace**. No sudo:

```sh
unshare -Urn sh capture.sh ~/kickcat-test /tmp/ecat.pcap 5
```

`capture.sh` creates `ecatA`/`ecatB`, runs `network_simulator -i ecatA -s .../freedom-k64f.json`,
runs `easycat_example -i ecatB`, captures `ether proto 0x88a4` for five seconds, prints the
master and simulator tails, and deletes the veth.

Verified on 2026-12-10 on `ulno-framework` (Arch, `uv` + Conan build):

```text
master:    input_slave_0: 777777777777777777777777
simulator: frame proc: min 911  max 1085  avg 999 µs  (n=1000, t=8s)
capture:   1,106 kB, 9,339 packets, 4.669 s
tshark:    eth.type 0x88a4; commands 0x0a,0x0b,0x04 (LRD, LWR, FPRD)
counter:   0 on the outgoing frame, 1 on the returned frame
```

The working counter is the acknowledgment: the request leaves with 0, the slave processes it, and
the frame returns with 1. There is no IP header, no port, and no socket. tcpdump sees both
directions on the veth, so ~2,000 frames/s for a 1 ms cycle.

Caveats: unprivileged user namespaces must be enabled. If they are disabled, run the same script as
root (`sudo sh capture.sh ...`). The cycle numbers are a software simulation, not a real-time
guarantee. The class capture from this run is `ethercat-kickcat.pcap.gz` (108 kB, about 5 s); it
opens directly in Wireshark.

**One command for the class.** In this directory:

```sh
unshare -Urn sh capture.sh ~/kickcat-test /tmp/ecat.pcap 5
wireshark /tmp/ecat.pcap   # filter: ecat
```
