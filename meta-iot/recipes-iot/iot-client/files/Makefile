# Build the IoT client on the PC:  make
# Cross-compile:                   make CXX=<target>-g++
CXX ?= g++
CXXFLAGS ?= -Wall -Wextra -std=c++17 -O2

SRCS = main.cpp TCPSocket.cpp UDPSocket.cpp ClientChannel.cpp
OBJS = $(SRCS:.cpp=.o)
HDRS = Socket.hpp TCPSocket.hpp UDPSocket.hpp Channel.hpp ClientChannel.hpp

all: client

client: $(OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $(OBJS)

%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) client

.PHONY: all clean
