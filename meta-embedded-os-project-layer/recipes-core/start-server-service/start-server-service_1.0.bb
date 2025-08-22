SUMMARY = "Start server service for Wayland"
DESCRIPTION = "Service script to start the server application under Wayland"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit update-rc.d

SRC_URI = "file://start-server"

do_install() {
    install -d ${D}${sysconfdir}/init.d
    install -m 0755 ${WORKDIR}/start-server ${D}${sysconfdir}/init.d/
}

INITSCRIPT_NAME = "start-server"
INITSCRIPT_PARAMS = "start 99 5 ." 