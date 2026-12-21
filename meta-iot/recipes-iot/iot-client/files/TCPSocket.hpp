#ifndef TCP_SOCKET_HPP
#define TCP_SOCKET_HPP

#include "Socket.hpp"

class TCPSocket : public Socket
{
private:
    int sockfd = -1;    // connected socket
    int listenfd = -1;  // only used by waitForConnect()

public:
    TCPSocket(const std::string& ip, int port);
    ~TCPSocket() override;

    void waitForConnect() override;
    void connect() override;
    void send(const std::string& message) override;
    void receive() override;
    void shutdown() override;
};

#endif
