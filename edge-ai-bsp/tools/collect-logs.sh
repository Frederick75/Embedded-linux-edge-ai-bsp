#!/usr/bin/env bash
set -euo pipefail
OUT="${1:-logs-$(date +%F-%H%M%S)}"
mkdir -p "$OUT"
journalctl -b > "$OUT/journalctl-b.txt" || true
dmesg > "$OUT/dmesg.txt" || true
ip a > "$OUT/ip-a.txt" || true
v4l2-ctl --list-devices > "$OUT/v4l2-devices.txt" || true
echo "saved to $OUT"
