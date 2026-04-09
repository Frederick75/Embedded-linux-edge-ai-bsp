#!/usr/bin/env bash
DEV="${1:-/dev/video0}"; OUT="${2:-capture.mp4}"
gst-launch-1.0 v4l2src device="$DEV" ! videoconvert ! x264enc tune=zerolatency ! h264parse ! mp4mux ! filesink location="$OUT"
