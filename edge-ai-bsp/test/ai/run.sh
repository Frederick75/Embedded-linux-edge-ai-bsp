#!/usr/bin/env bash
set -e
./userland/build/ai-service/ai-service --device /dev/video0 --width 640 --height 480 --fps 5
