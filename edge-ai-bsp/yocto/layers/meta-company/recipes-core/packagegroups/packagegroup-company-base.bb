SUMMARY = "Base packages for edge-ai-bsp"
LICENSE = "MIT"
inherit packagegroup
RDEPENDS:${PN} = "bash coreutils iproute2 ethtool procps util-linux"
