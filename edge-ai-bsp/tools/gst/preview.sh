#!/usr/bin/env bash
gst-launch-1.0 v4l2src device="${1:-/dev/video0}" ! videoconvert ! autovideosink
