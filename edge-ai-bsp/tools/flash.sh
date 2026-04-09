#!/usr/bin/env bash
set -euo pipefail
IMAGE="${1:-}"; DEV="${2:-}"; if [[ -z "$IMAGE" || -z "$DEV" ]]; then echo "usage: $0 <image.wic.gz> </dev/sdX>"; exit 1; fi
gunzip -c "$IMAGE" | sudo dd of="$DEV" bs=4M status=progress conv=fsync
sync
