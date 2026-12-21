#include "UDPSocket.hpp"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

static std::runtime_error socketError(const std::string& what)
{
    return std::runtime_error(what + ": " + std::strerror(errno));
}

UDPSocket::UDPSocket(const std::string& ip, int port) : Socket(ip, port) {}

UDPSocket::~UDPSocket()
{
    shutdown();
}

void UDPSocket::waitForConnect()
{
    sockfd = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
        throw socketError("UDP socket");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (::bind(sockfd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
        throw socketError("UDP bind");

    // the first datagram tells us who the peer is
    char buffer[1024];
    socklen_t len = sizeof(peer);
    ssize_t n = ::recvfrom(sockfd, buffer, sizeof(buffer), 0, reinterpret_cast<sockaddr*>(&peer), &len);
    if (n < 0)
        throw socketError("UDP recvfrom");
    open = true;
}

void UDPSocket::connect()
{
    sockfd = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
        throw socketError("UDP socket");

    peer = sockaddr_in{};
    peer.sin_family = AF_INET;
    peer.sin_port = htons(port);
    if (::inet_pton(AF_INET, ip.c_str(), &peer.sin_addr) != 1)
        throw std::runtime_error("Invalid server IP address: " + ip);

    open = true;
    send("connect\n");   // let the server learn our address
}

void UDPSocket::send(const std::string& message)
{
    ssize_t n = ::sendto(sockfd, message.data(), message.size(), 0,
                         reinterpret_cast<sockaddr*>(&peer), sizeof(peer));
    if (n < 0)
        throw socketError("UDP sendto");
}

void UDPSocket::receive()
{
    char buffer[1024];
    sockaddr_in from{};
    socklen_t len = sizeof(from);
    ssize_t n = ::recvfrom(sockfd, buffer, sizeof(buffer), 0, reinterpret_cast<sockaddr*>(&from), &len);
    if (n < 0)
    {
        lastReceived.clear();
        open = false;
        return;
    }
    lastReceived.assign(buffer, static_cast<size_t>(n));
}

void UDPSocket::shutdown()
{
    if (sockfd != -1)
    {
        ::close(sockfd);
        sockfd = -1;
    }
    open = false;
}
