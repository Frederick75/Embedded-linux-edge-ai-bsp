#!/usr/bin/env bash
set -e
ip a
ethtool eth0 || true
