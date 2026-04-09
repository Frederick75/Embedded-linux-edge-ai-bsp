#!/usr/bin/env bash
set -e
URL="${1:-rtsp://127.0.0.1:8554/live}"
gst-launch-1.0 rtspsrc location="$URL" latency=100 ! rtph264depay ! avdec_h264 ! autovideosink
