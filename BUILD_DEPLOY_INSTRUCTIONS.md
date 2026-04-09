# Build and Deploy Instructions

## 1. Host prerequisites

### Ubuntu / Debian packages
```bash
sudo apt update
sudo apt install -y \
  build-essential cmake ninja-build pkg-config git \
  gstreamer1.0-tools gstreamer1.0-plugins-base \
  gstreamer1.0-plugins-good gstreamer1.0-plugins-bad \
  libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev \
  libgstrtspserver-1.0-dev \
  v4l-utils curl jq python3 python3-pip
```

Optional:
```bash
sudo apt install -y libtensorflow-lite-dev || true
```

---

## 2. Build userland on a Linux host

```bash
cd userland
cmake -S . -B build -G Ninja
cmake --build build -j
```

Expected outputs:
```bash
userland/build/media-service/media-service
userland/build/stream-service/stream-service
userland/build/ai-service/ai-service
```

---

## 3. Local laptop demo

### Probe webcam
```bash
./build/media-service/media-service --device /dev/video0 --probe
```

### Run RTSP service
```bash
./build/stream-service/stream-service \
  --device /dev/video0 \
  --mount /live \
  --port 8554
```

### Open RTSP stream from client
```bash
gst-launch-1.0 rtspsrc location=rtsp://127.0.0.1:8554/live latency=100 ! \
  rtph264depay ! avdec_h264 ! videoconvert ! autovideosink
```

### Run AI service
```bash
./build/ai-service/ai-service \
  --device /dev/video0 \
  --model ./ai-service/models/README.md \
  --width 640 --height 480 --fps 5
```

---

## 4. Enable TensorFlow Lite build

```bash
cd userland
cmake -S . -B build -G Ninja -DEDGE_ENABLE_TFLITE=ON
cmake --build build -j
```

If TensorFlow Lite headers/libraries are not present, keep the default mock backend.

---

## 5. Yocto build

### Prepare workspace
```bash
mkdir -p ~/yocto-edge && cd ~/yocto-edge
git clone git://git.yoctoproject.org/poky -b scarthgap
git clone git://git.openembedded.org/meta-openembedded -b scarthgap
cp -r /path/to/edge-ai-bsp/yocto/layers/meta-company .
```

### Initialize build environment
```bash
source poky/oe-init-build-env
bitbake-layers add-layer ../meta-openembedded/meta-oe
bitbake-layers add-layer ../meta-openembedded/meta-python
bitbake-layers add-layer ../meta-openembedded/meta-multimedia
bitbake-layers add-layer ../meta-company
```

### Set machine and init system
```bash
echo 'MACHINE = "myboard"' >> conf/local.conf
echo 'DISTRO_FEATURES:append = " systemd"' >> conf/local.conf
echo 'VIRTUAL-RUNTIME_init_manager = "systemd"' >> conf/local.conf
```

### Build image
```bash
bitbake myboard-image
```

Expected artifact:
```bash
tmp/deploy/images/myboard/myboard-image-*.wic.gz
```

---

## 6. Deploy to board

### Flash image
```bash
gunzip -c tmp/deploy/images/myboard/myboard-image-*.wic.gz | \
  sudo dd of=/dev/sdX bs=4M status=progress conv=fsync
sync
```

### Boot checklist
- Insert flashed SD card or write to eMMC
- Connect UART at `115200 8N1`
- Power on target
- Confirm Linux boots without panic

---

## 7. Start services on target

```bash
systemctl enable media-service stream-service ai-service
systemctl start media-service stream-service ai-service
```

Check status:
```bash
systemctl status media-service stream-service ai-service
journalctl -u stream-service -f
```

---

## 8. Validation commands

### BSP / boot
```bash
dmesg -T | tail -200
ip a
```

### Camera
```bash
media-ctl -p
v4l2-ctl --list-devices
v4l2-ctl -d /dev/video0 --all
```

### Audio
```bash
aplay -l
arecord -l
```

### Streaming
```bash
gst-launch-1.0 rtspsrc location=rtsp://127.0.0.1:8554/live latency=100 ! \
  rtph264depay ! avdec_h264 ! videoconvert ! autovideosink
```

### AI
```bash
/usr/bin/ai-service --device /dev/video0 --width 640 --height 480 --fps 5
```

---

## 9. Common debug commands

```bash
dmesg -T | less
journalctl -b
perf top
```

---

## 10. Production completion checklist

Before calling this hardware-ready, add:
- real CSI/ISP register programming
- real sensor register tables
- real ALSA machine wiring
- hardware H.264/H.265 encoder integration
- NPU/GPU delegate integration
- board-specific power, clock, reset, regulator, DMA tuning
