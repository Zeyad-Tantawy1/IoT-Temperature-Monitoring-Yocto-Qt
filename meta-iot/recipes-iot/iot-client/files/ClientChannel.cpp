#include "ClientChannel.hpp"

#include <sstream>

static std::string trim(const std::string& s)
{
    const char* ws = " \t\r\n";
    size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos)
        return "";
    size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

static std::string format(double value)   // 35 -> "35", 35.5 -> "35.5"
{
    std::ostringstream ss;
    ss << value;
    return ss.str();
}

ClientChannel::ClientChannel(Socket* socket, std::istream& in, std::ostream& out)
    : Channel(socket), in(in), out(out)
{
}

void ClientChannel::start()
{
    out << "Attempting to connect to server " << channelSocket->address() << ":"
        << channelSocket->portNumber() << "..." << std::endl;
    channelSocket->connect();
    running = true;
    out << "Connected. Awaiting threshold setting..." << std::endl;
    out << "LED Status: " << (ledOn ? "ON" : "OFF") << std::endl;
}

void ClientChannel::stop()
{
    running = false;
    channelSocket->shutdown();
}

void ClientChannel::send(const std::string& message)
{
    channelSocket->send(message);
}

void ClientChannel::receive()
{
    channelSocket->receive();
    buffer += channelSocket->received();
}

bool ClientChannel::nextLine(std::string& line)
{
    size_t pos;
    while ((pos = buffer.find('\n')) == std::string::npos)
    {
        if (!channelSocket->isOpen())
            return false;
        receive();
        if (!channelSocket->isOpen() && buffer.find('\n') == std::string::npos)
        {
            if (buffer.empty())
                return false;
            buffer += '\n';   // last line without a newline
        }
    }
    line = trim(buffer.substr(0, pos));
    buffer.erase(0, pos + 1);
    return true;
}

bool ClientChannel::readTemperature(double& value)
{
    while (true)
    {
        out << "Enter temperature: " << std::flush;
        std::string text;
        if (!std::getline(in, text))
            return false;   // end of input
        std::istringstream ss(trim(text));
        double v;
        std::string extra;
        if (ss >> v && !(ss >> extra))
        {
            value = v;
            return true;
        }
        out << "Please enter a number (e.g. 35)." << std::endl;
    }
}

void ClientChannel::updateLed()
{
    bool newState = (threshold && temperature) ? ledStatus(*temperature, *threshold) : false;
    ledOn = newState;
}

void ClientChannel::handleGetTemp()
{
    double value;
    if (!readTemperature(value))
    {
        out << "\nNo more input, closing." << std::endl;
        stop();
        return;
    }
    out << "Sending temperature: " << format(value) << "°C" << std::endl;
    send(format(value) + "\n");

    bool before = ledOn;
    temperature = value;
    updateLed();
    if (threshold && ledOn != before)
        out << "LED Status: " << (ledOn ? "ON" : "OFF") << std::endl;
}

void ClientChannel::handleSetThreshold(const std::string& rest)
{
    // the value can be on the same line ("set threshold 40") or on the next one
    std::string valueText = trim(rest);
    if (valueText.empty() && !nextLine(valueText))
        return;

    std::istringstream ss(valueText);
    double value;
    if (!(ss >> value))
    {
        out << "Invalid threshold received: [" << valueText << "]" << std::endl;
        return;
    }
    threshold = value;
    updateLed();
    out << "Received new threshold: " << format(value) << "°C – LED Status: "
        << (ledOn ? "ON" : "OFF") << std::endl;
}

void ClientChannel::run()
{
    const std::string setCmd = "set threshold";
    std::string line;
    while (running && nextLine(line))
    {
        if (line.empty())
            continue;
        if (line == "connect")   // ignore our own UDP hello if it is echoed back
            continue;

        if (line == "get Temp")
        {
            out << "Received command: get Temp" << std::endl;
            handleGetTemp();
        }
        else if (line.compare(0, setCmd.size(), setCmd) == 0)
        {
            out << "Received command: set threshold" << std::endl;
            handleSetThreshold(line.substr(setCmd.size()));
        }
        else
        {
            out << "Unknown command: [" << line << "]" << std::endl;
        }
    }
    if (running)
        out << "Server disconnected." << std::endl;
    stop();
}
