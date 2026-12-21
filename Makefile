# Build both applications on the PC:
#   make client      C++ client (runs on Linux; Yocto builds the same sources for QEMU)
#   make server      Qt6 GUI server (needs Qt 6 with Widgets, Network, Charts)
#   make clean
# Qt not on the PATH?  make server QT_PREFIX=$HOME/Qt/6.x.x/gcc_64
CLIENT_DIR = meta-iot/recipes-iot/iot-client/files
SERVER_DIR = server/IoT_Server
BUILD_DIR  = build/server
QT_PREFIX ?=

all: client server

client:
	$(MAKE) -C $(CLIENT_DIR)
	@echo "Client: $(CLIENT_DIR)/client"

server:
	cmake -S $(SERVER_DIR) -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release $(if $(QT_PREFIX),-DCMAKE_PREFIX_PATH=$(QT_PREFIX))
	cmake --build $(BUILD_DIR) -j
	@echo "Server: $(BUILD_DIR)/IoT_Server"

clean:
	$(MAKE) -C $(CLIENT_DIR) clean
	rm -rf build

.PHONY: all client server clean
