#!/usr/bin/env bash
DEV="${1:-/dev/video0}"; HOST="${2:-127.0.0.1}"; PORT="${3:-5004}"
gst-launch-1.0 v4l2src device="$DEV" ! videoconvert ! x264enc tune=zerolatency speed-preset=ultrafast bitrate=2048 ! h264parse ! rtph264pay pt=96 ! udpsink host="$HOST" port="$PORT"
