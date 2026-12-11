#!/bin/sh
# Capture EtherCAT frames from the KickCAT simulator without root.
#
# Usage:
#   unshare -Urn sh capture.sh <kickcat-dir> <out.pcap> [seconds]
#
# Example:
#   unshare -Urn sh capture.sh ~/kickcat-test /tmp/ecat.pcap 5
#
# Linux only: it needs iproute2, tcpdump, timeout, and unprivileged user
# namespaces. The veth pair and the capture live inside a throwaway network
# namespace, so no sudo and no host interface changes.
set -u

K=${1:?usage: capture.sh <kickcat-dir> <out.pcap> [seconds]}
OUT=${2:?usage: capture.sh <kickcat-dir> <out.pcap> [seconds]}
DURATION=${3:-5}
SIM_PID=
MASTER_PID=
SIM_LOG=${OUT}.sim.log
MASTER_LOG=${OUT}.master.log
TCPDUMP_LOG=${OUT}.tcpdump.log

if [ "$(id -u)" -ne 0 ]; then
    echo "run this inside 'unshare -Urn' (or as root)" >&2
    exit 1
fi

cleanup() {
    [ -n "$SIM_PID" ] && kill "$SIM_PID" 2>/dev/null
    [ -n "$MASTER_PID" ] && kill "$MASTER_PID" 2>/dev/null
    ip link del ecatA 2>/dev/null
}
trap cleanup EXIT INT TERM

ip link add ecatA type veth peer name ecatB
ip link set ecatA up
ip link set ecatB up

# Simulator on one end of the virtual cable, master on the other.
"$K/build/simulation/network_simulator" -i ecatA -s "$K/simulation/slave_configs/freedom-k64f.json" >"$SIM_LOG" 2>&1 &
SIM_PID=$!
sleep 2

"$K/build/examples/master/easycat/easycat_example" -i ecatB >"$MASTER_LOG" 2>&1 &
MASTER_PID=$!
sleep 1

timeout "$DURATION" tcpdump -i ecatA -w "$OUT" 'ether proto 0x88a4' >"$TCPDUMP_LOG" 2>&1 || true

echo '--- master log (tail) ---'
tail -n 15 "$MASTER_LOG"
echo '--- simulator log (tail) ---'
tail -n 10 "$SIM_LOG"
echo '--- capture ---'
ls -l "$OUT"
