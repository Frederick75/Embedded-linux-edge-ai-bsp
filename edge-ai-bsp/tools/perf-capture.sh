#!/usr/bin/env bash
set -euo pipefail
DUR="${1:-10}"
perf record -g -a sleep "$DUR"
perf report
