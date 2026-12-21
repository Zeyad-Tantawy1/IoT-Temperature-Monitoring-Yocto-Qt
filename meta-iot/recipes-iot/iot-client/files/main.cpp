#include "ClientChannel.hpp"
#include "TCPSocket.hpp"
#include "UDPSocket.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

// Usage: client [server_ip] [port] [tcp|udp]
//   defaults: 192.168.100.9 8080 tcp
//   from QEMU with user networking (slirp) the host laptop is 10.0.2.2,
//   with runqemu's tap networking it is 192.168.7.1
int main(int argc, char* argv[])
{
    std::string ip = argc > 1 ? argv[1] : "192.168.100.9";
    std::string protocol = argc > 3 ? argv[3] : "tcp";
    int port = 8080;
    try
    {
        if (argc > 2)
            port = std::stoi(argv[2]);
    }
    catch (const std::exception&)
    {
        std::cerr << "Invalid port: " << argv[2] << "\n";
        return 1;
    }

    std::unique_ptr<Socket> socket;
    if (protocol == "tcp")
        socket = std::make_unique<TCPSocket>(ip, port);
    else if (protocol == "udp")
        socket = std::make_unique<UDPSocket>(ip, port);
    else
    {
        std::cerr << "Protocol must be tcp or udp\n"
                  << "Usage: " << argv[0] << " [server_ip] [port] [tcp|udp]\n";
        return 1;
    }

    ClientChannel client(socket.get(), std::cin, std::cout);   // polymorphism: Socket* is TCP or UDP
    try
    {
        client.start();
        client.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
