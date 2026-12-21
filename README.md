# 🌡️ IoT Temperature Monitoring — Yocto (QEMU) Client + Qt6 Server

![C++17](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus&logoColor=white)
![Qt6](https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white)
![Yocto](https://img.shields.io/badge/Yocto-kirkstone-4E9D2D)
![QEMU](https://img.shields.io/badge/QEMU-qemux86--64-FF6600)

An embedded IoT system built for the Embedded Linux diploma (Edges for Training):

* a **C++ client** that runs in a **custom Yocto Linux image** under **QEMU** and plays the temperature sensor and the
  LED;
* a **Qt6 desktop server** that monitors the temperature live, plots its history and sets the critical threshold.

They talk over **TCP or UDP** sockets, wrapped in object-oriented C++ classes.

![Demo: the Qt server's LED turns red when the temperature passes the threshold, then the History tab](docs/demo.gif)

*Demo (2× speed): Real Time tab with the LED switching from green to red as the temperature crosses the threshold,
then the History chart. Recorded with the first version of the client, which sent random temperatures (right-hand
terminal); the current client asks the user for each value.*

## ⚙️ How it works

```
 Qt6 server (laptop)                                   C++ client (Yocto image in QEMU)
 ┌───────────────────────────┐   "get Temp\n"          ┌─────────────────────────────────┐
 │ Real Time: value + LED    │ ──────────────────────► │ Enter temperature: 35           │
 │ History:   line chart     │ ◄────────────────────── │ Sending temperature: 35°C       │
 │ Config:    threshold      │   "35\n"                │                                 │
 │            [Apply] ───────┼── "set threshold\n40\n"►│ Received new threshold: 40°C    │
 └───────────────────────────┘                         │ – LED Status: OFF               │
        TCP or UDP, port 8080                          └─────────────────────────────────┘
```

* The server asks for the temperature (`get Temp`); the user types it in the QEMU terminal and the client sends it back.
  The server shows it, adds it to the chart, colours its LED (red when the temperature is at or above the
  threshold, green otherwise) and asks again.
* Pressing **Apply** in the Config tab sends `set threshold` followed by the value; the client updates its LED.
* **LED rule (both sides):** ON / red when temperature ≥ threshold.
* **UDP:** the client first sends `connect` so the server learns its address; after that the messages are the same.

## 🧱 Design (OOP)

```
Socket (abstract)                     Channel (abstract)
  waitForConnect / connect /            Socket* channelSocket
  send / receive / shutdown             start / stop / send / receive
   ├── TCPSocket                         └── ClientChannel  (protocol, user input, LED)
   └── UDPSocket
```
`main.cpp` picks `TCPSocket` or `UDPSocket` at run time and hands it to `ClientChannel` as a `Socket*`
(polymorphism). The server uses Qt's `QTcpServer` and `QUdpSocket` on the same port.

## 📂 Repository

```
meta-iot/                         Yocto layer
├── conf/layer.conf
└── recipes-iot/iot-client/
    ├── iot-client_1.0.bb         compiles the client, installs /usr/bin/client
    └── files/                    client sources + Makefile
server/IoT_Server/                Qt6 project (CMake): main window with Real Time, History, Config tabs
Makefile                          make client / make server
```

## 🚀 Run it

**1. Server (laptop)**
```bash
make server QT_PREFIX=$HOME/Qt/6.x.x/gcc_64     # or open server/IoT_Server in Qt Creator
./build/server/IoT_Server                         # listens on TCP and UDP port 8080
```

**2. Yocto image with the client**
```bash
cd poky && source oe-init-build-env
bitbake-layers add-layer /path/to/meta-iot
echo 'IMAGE_INSTALL:append = " iot-client"' >> conf/local.conf     # MACHINE = "qemux86-64"
bitbake core-image-minimal
runqemu qemux86-64 nographic
```

**3. Client (inside QEMU)**
```bash
client 192.168.7.1 8080 tcp     # runqemu tap network: the laptop is 192.168.7.1
client 10.0.2.2 8080 udp        # QEMU user networking (slirp): the laptop is 10.0.2.2
```
Usage: `client [server_ip] [port] [tcp|udp]` (defaults: `192.168.100.9 8080 tcp`).
The client can also be built and tried on the laptop itself: `make client`.

Example client session:
```
Attempting to connect to server 192.168.7.1:8080...
Connected. Awaiting threshold setting...
LED Status: OFF
Received command: get Temp
Enter temperature: 35
Sending temperature: 35°C
Received command: set threshold
Received new threshold: 30°C – LED Status: ON
```

## ✅ Tested

* Client against the Qt server over **TCP and UDP** (server headless): temperatures typed in reach the server and it
  asks again.
* Client against a scripted server for `set threshold` and the LED in both directions; non-numeric input is rejected.
* `bitbake iot-client` for `qemux86-64` (cross-compile + package QA pass).

## 🛠️ Tech

C++17 · POSIX sockets (TCP/UDP) · Qt 6 (Widgets, Network, Charts) · CMake · Yocto Project (kirkstone) · BitBake · QEMU

---

Built by **Zeyad Tantawy** ·
[LinkedIn](https://www.linkedin.com/in/zeyad-tantawy-6a5859314/) · [GitHub](https://github.com/Zeyad-Tantawy1)
