#ifndef CLIENT_CHANNEL_HPP
#define CLIENT_CHANNEL_HPP

#include "Channel.hpp"

#include <istream>
#include <optional>
#include <ostream>
#include <string>

// Client side of the protocol. The server sends one command per line:
//   "get Temp"       -> ask the user for the temperature and send it back ("35\n")
//   "set threshold"  -> the next line is the new threshold ("40"); update the LED
class ClientChannel : public Channel
{
private:
    std::istream& in;    // where the user types the temperature
    std::ostream& out;   // terminal output
    std::string buffer;  // received text not handled yet
    bool running = false;

    std::optional<double> threshold;
    std::optional<double> temperature;
    bool ledOn = false;

    bool nextLine(std::string& line);   // waits until a whole line has arrived
    bool readTemperature(double& value);
    void handleGetTemp();
    void handleSetThreshold(const std::string& rest);
    void updateLed();

public:
    ClientChannel(Socket* socket, std::istream& in, std::ostream& out);

    void start() override;               // connect and print the first status
    void stop() override;
    void send(const std::string& message) override;
    void receive() override;              // read one chunk from the socket into the buffer
    void run();                           // handle commands until the server leaves

    // LED rule: ON when the temperature is at or above the critical threshold
    static bool ledStatus(double temperature, double threshold) { return temperature >= threshold; }
};

#endif
