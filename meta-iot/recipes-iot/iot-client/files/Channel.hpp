#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Socket.hpp"

#include <string>

// Abstract channel (from the project brief): talks through any Socket (TCP or UDP).
class Channel
{
protected:
    Socket* channelSocket;

public:
    explicit Channel(Socket* socket) : channelSocket(socket) {}
    virtual ~Channel() = default;

    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void send(const std::string& message) = 0;
    virtual void receive() = 0;
};

#endif
