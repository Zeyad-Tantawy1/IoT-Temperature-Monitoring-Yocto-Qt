#ifndef UDP_SOCKET_HPP
#define UDP_SOCKET_HPP

#include "Socket.hpp"

#include <netinet/in.h>

// UDP has no connection, so connect() sends a "connect" datagram to tell the server
// where the client is, and waitForConnect() waits for that first datagram.
class UDPSocket : public Socket
{
private:
    int sockfd = -1;
    sockaddr_in peer{};

public:
    UDPSocket(const std::string& ip, int port);
    ~UDPSocket() override;

    void waitForConnect() override;
    void connect() override;
    void send(const std::string& message) override;
    void receive() override;
    void shutdown() override;
};

#endif
