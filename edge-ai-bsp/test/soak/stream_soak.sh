#!/usr/bin/env bash
set -e
for i in $(seq 1 10); do timeout 10 ./userland/build/stream-service/stream-service --device /dev/video0 --port 8554 || true; done
