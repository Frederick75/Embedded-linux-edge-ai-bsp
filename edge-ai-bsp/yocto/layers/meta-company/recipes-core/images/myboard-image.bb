SUMMARY = "Edge AI BSP image for myboard"
LICENSE = "MIT"
IMAGE_FEATURES += "ssh-server-openssh package-management"
IMAGE_INSTALL += " packagegroup-core-boot media-service stream-service ai-service v4l-utils alsa-utils ethtool iproute2 gstreamer1.0 gstreamer1.0-plugins-base gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-rtsp-server "
inherit core-image
