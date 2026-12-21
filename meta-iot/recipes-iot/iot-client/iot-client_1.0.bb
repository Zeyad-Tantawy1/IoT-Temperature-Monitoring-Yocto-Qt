SUMMARY = "IoT temperature client (TCP/UDP) for the QEMU image"
DESCRIPTION = "Terminal client: connects to the Qt6 server, answers 'get Temp' with a temperature typed by the user \
and shows the simulated LED status after each 'set threshold'."
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "file://Socket.hpp \
           file://TCPSocket.hpp \
           file://TCPSocket.cpp \
           file://UDPSocket.hpp \
           file://UDPSocket.cpp \
           file://Channel.hpp \
           file://ClientChannel.hpp \
           file://ClientChannel.cpp \
           file://main.cpp \
           file://Makefile"

S = "${WORKDIR}"

do_compile() {
    ${CXX} ${CXXFLAGS} -std=c++17 ${LDFLAGS} \
        main.cpp TCPSocket.cpp UDPSocket.cpp ClientChannel.cpp \
        -o client
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 client ${D}${bindir}/client
}
