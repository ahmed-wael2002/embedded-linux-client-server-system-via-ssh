SUMMARY = "project raspberrypi image"
DESCRIPTION = "A raspberryPi image that includes the application binaries"
LICENSE = "MIT"

inherit core-image

IMAGE_INSTALL:append = " \
    client \
    server \
    qtbase \
    qtbase-plugins \
    qtdeclarative \
    qtquickcontrols2 \
    qtwayland \
    weston \
    weston-examples \
    openssh \
    bash \
    nano \
    coreutils \
    net-tools \
    dhcpcd \
    ethtool \
    iproute2 \
    networkmanager \
    networkmanager-nmcli \
    networkmanager-wifi \
    wpa-supplicant \
    networkmanager-nmtui \
    network-config \
    start-server-service \
"