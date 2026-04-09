#!/usr/bin/env bash
set -e
media-ctl -p || true
v4l2-ctl --list-devices
v4l2-ctl -d /dev/video0 --all
