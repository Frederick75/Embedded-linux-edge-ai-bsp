SUMMARY = "ai-service"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
SRC_URI = "file://ai-service.service"
inherit systemd
SYSTEMD_SERVICE:${PN} = "ai-service.service"
do_install() {
    install -d ${D}/usr/bin
    install -d ${D}${systemd_system_unitdir}
    cat > ${D}/usr/bin/ai-service <<'EOF'
#!/bin/sh
echo "ai-service placeholder from Yocto package; replace with real binary packaging"
sleep infinity
EOF
    chmod 0755 ${D}/usr/bin/ai-service
    install -m 0644 ${WORKDIR}/ai-service.service ${D}${systemd_system_unitdir}/ai-service.service
}
FILES:${PN} += " /usr/bin/ai-service ${systemd_system_unitdir}/ai-service.service "
