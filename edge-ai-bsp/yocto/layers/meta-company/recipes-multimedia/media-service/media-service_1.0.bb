SUMMARY = "media-service"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
SRC_URI = "file://media-service.service"
inherit systemd
SYSTEMD_SERVICE:${PN} = "media-service.service"
do_install() {
    install -d ${D}/usr/bin
    install -d ${D}${systemd_system_unitdir}
    cat > ${D}/usr/bin/media-service <<'EOF'
#!/bin/sh
echo "media-service placeholder from Yocto package; replace with real binary packaging"
sleep infinity
EOF
    chmod 0755 ${D}/usr/bin/media-service
    install -m 0644 ${WORKDIR}/media-service.service ${D}${systemd_system_unitdir}/media-service.service
}
FILES:${PN} += " /usr/bin/media-service ${systemd_system_unitdir}/media-service.service "
