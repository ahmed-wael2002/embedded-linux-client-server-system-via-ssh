SUMMARY = "Network configuration for project"
DESCRIPTION = "NetworkManager configuration files for wlan0 and eth0"
LICENSE = "MIT"

inherit allarch

do_install() {
    install -d ${D}${sysconfdir}/NetworkManager/conf.d
    install -d ${D}${sysconfdir}/NetworkManager/system-connections

    # Create NetworkManager configuration
    cat > ${D}${sysconfdir}/NetworkManager/conf.d/10-globally-managed-devices.conf << EOF
[keyfile]
unmanaged-devices=*
EOF

    # Create ethernet connection
    cat > ${D}${sysconfdir}/NetworkManager/system-connections/eth0.nmconnection << EOF
[connection]
id=eth0
type=ethernet
interface-name=eth0
autoconnect=true

[ethernet]
mac-address-blacklist=

[ipv4]
method=auto

[ipv6]
method=auto
EOF

    # Create wireless connection
    cat > ${D}${sysconfdir}/NetworkManager/system-connections/wlan0.nmconnection << EOF
[connection]
id=wlan0
type=wifi
interface-name=wlan0
autoconnect=true

[wifi]
mode=infrastructure

[ipv4]
method=auto

[ipv6]
method=auto
EOF

    # Set proper permissions for NetworkManager configuration files
    chmod 600 ${D}${sysconfdir}/NetworkManager/system-connections/*.nmconnection
}

FILES:${PN} = "${sysconfdir}/NetworkManager/conf.d/* ${sysconfdir}/NetworkManager/system-connections/*" 