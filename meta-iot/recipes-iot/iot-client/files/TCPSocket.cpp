#include "TCPSocket.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

static std::runtime_error socketError(const std::string& what)
{
    return std::runtime_error(what + ": " + std::strerror(errno));
}

TCPSocket::TCPSocket(const std::string& ip, int port) : Socket(ip, port) {}

TCPSocket::~TCPSocket()
{
    shutdown();
}

void TCPSocket::waitForConnect()
{
    listenfd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0)
        throw socketError("TCP socket");

    int yes = 1;
    ::setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (::bind(listenfd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
        throw socketError("TCP bind");
    if (::listen(listenfd, 1) < 0)
        throw socketError("TCP listen");

    sockfd = ::accept(listenfd, nullptr, nullptr);
    if (sockfd < 0)
        throw socketError("TCP accept");
    open = true;
}

void TCPSocket::connect()
{
    sockfd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        throw socketError("TCP socket");

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    if (::inet_pton(AF_INET, ip.c_str(), &server.sin_addr) != 1)
        throw std::runtime_error("Invalid server IP address: " + ip);

    if (::connect(sockfd, reinterpret_cast<sockaddr*>(&server), sizeof(server)) < 0)
        throw socketError("TCP connect to " + ip + ":" + std::to_string(port));
    open = true;
}

void TCPSocket::send(const std::string& message)
{
    size_t sent = 0;
    while (sent < message.size())   // send() may write only part of the data
    {
        ssize_t n = ::send(sockfd, message.data() + sent, message.size() - sent, MSG_NOSIGNAL);
        if (n <= 0)
        {
            open = false;
            throw socketError("TCP send");
        }
        sent += static_cast<size_t>(n);
    }
}

void TCPSocket::receive()
{
    char buffer[1024];
    ssize_t n = ::recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0)
    {
        lastReceived.clear();
        open = false;            // server closed the connection
        return;
    }
    lastReceived.assign(buffer, static_cast<size_t>(n));
}

void TCPSocket::shutdown()
{
    if (sockfd != -1)
    {
        ::close(sockfd);
        sockfd = -1;
    }
    if (listenfd != -1)
    {
        ::close(listenfd);
        listenfd = -1;
    }
    open = false;
}
