# edge-ai-bsp

Production-oriented Embedded Linux BSP scaffold with Yocto, DTS/kernel driver skeletons, GStreamer RTSP streaming, and AI inference.

## Important note
This is a **production-oriented scaffold**, not a vendor-complete BSP. The drivers use real Linux subsystem APIs and realistic service layout, but SoC-specific register programming, ISP tuning, hardware encoder integration, and board-specific clock/reset/regulator details still need to be filled in for the target hardware.

## Quick start
### Build userland
```bash
cd userland
cmake -S . -B build -G Ninja
cmake --build build -j
```

### Probe camera
```bash
./build/media-service/media-service --device /dev/video0 --probe
```

### Run RTSP server
```bash
./build/stream-service/stream-service --device /dev/video0 --mount /live --port 8554
```

### Run AI service
```bash
./build/ai-service/ai-service --device /dev/video0 --width 640 --height 480 --fps 5
```

## Enable real TensorFlow Lite backend
```bash
cmake -S . -B build -G Ninja -DEDGE_ENABLE_TFLITE=ON
cmake --build build -j
```

## Yocto build
1. Create workspace and clone poky + meta-openembedded.
2. Copy `yocto/layers/meta-company` into the workspace.
3. Add layers:
```bash
source poky/oe-init-build-env
bitbake-layers add-layer ../meta-openembedded/meta-oe
bitbake-layers add-layer ../meta-openembedded/meta-python
bitbake-layers add-layer ../meta-openembedded/meta-multimedia
bitbake-layers add-layer ../meta-company
echo 'MACHINE = "myboard"' >> conf/local.conf
echo 'DISTRO_FEATURES:append = " systemd"' >> conf/local.conf
echo 'VIRTUAL-RUNTIME_init_manager = "systemd"' >> conf/local.conf
bitbake myboard-image
```

## Deploy image
```bash
gunzip -c tmp/deploy/images/myboard/myboard-image-*.wic.gz | \
  sudo dd of=/dev/sdX bs=4M status=progress conv=fsync
sync
```

## Target runtime
```bash
systemctl enable media-service stream-service ai-service
systemctl start media-service stream-service ai-service
journalctl -u stream-service -f
```
