#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <string>

// Abstract socket: the common behaviour of TCP and UDP (from the project brief).
// receive() stores what arrived; read it with received().
class Socket
{
protected:
    std::string ip;
    int port;
    std::string lastReceived;
    bool open = false;

public:
    Socket(const std::string& ip, int port) : ip(ip), port(port) {}
    virtual ~Socket() = default;

    virtual void waitForConnect() = 0;              // server side: wait for a peer on `port`
    virtual void connect() = 0;                     // client side: connect to ip:port
    virtual void send(const std::string& message) = 0;
    virtual void receive() = 0;                     // blocks until data arrives (or the peer leaves)
    virtual void shutdown() = 0;

    const std::string& received() const { return lastReceived; }
    bool isOpen() const { return open; }
    const std::string& address() const { return ip; }
    int portNumber() const { return port; }
};

#endif
