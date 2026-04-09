SUMMARY = "Linux kernel additions for myboard"
LICENSE = "GPL-2.0-only"
inherit module
SRC_URI += " file://myboard.dts file://mycam-sensor.c file://myisp-capture.c "
S = "${WORKDIR}"
do_compile() { :; }
do_install() {
    install -d ${D}/boot
    install -m 0644 ${WORKDIR}/myboard.dts ${D}/boot/myboard.dts
}
FILES:${PN} += "/boot/myboard.dts"
