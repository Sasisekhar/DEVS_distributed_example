#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include <vector>

#include <iomanip>

// #include "cadmium/modeling/distributed/port.hpp"
#include "cadmium/simulation/distributed/simulator.hpp"
#include "cadmium/simulation/logger/stdout.hpp"
#include "include/generator.hpp"

using namespace cadmium;

// #define NO_LOGGING

std::pair<std::string, double> split_delim(std::string input, std::string delim) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    std::string token;
    while ((pos = input.find(delim)) != std::string::npos) {
        token = input.substr(0, pos);
        tokens.push_back(token);
        input.erase(0, pos + delim.length());
    }
    tokens.push_back(input);

    std::string event = "err";
    double time = -1;

    if(tokens.size() != 2) {
        std::cerr << "Malformed input from server" << std::endl;
        return {event, time};
    } else {
        event = tokens.at(0);
        time = stod(tokens.at(1));
    }

    return {event, time};
}

void send_event(const std::string& event, double time, int connectionSocket) {
    std::string msg = event + "," + std::to_string(time) + "\n";
    send(connectionSocket, msg.data(), msg.size(), 0);
}

void print_bytes(std::vector<std::byte> bytes) {
    // Set output stream to hexadecimal, uppercase, and fill with '0'
    std::cout << std::hex << std::uppercase << std::setfill('0');

    for (auto const b : bytes) {
        // Cast each std::byte to int before printing
        std::cout << std::setw(2) << std::to_integer<int>(b) << ' ';
    }

    // Reset stream manipulators to default decimal and no fill
    std::cout << std::dec << std::setfill(' ');
}

int main(int argc, char** argv) {

    // creating socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // specifying address
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    // Convert IPv4 and IPv6 addresses from text to binary
    if (inet_pton(AF_INET, "134.117.53.23", &serverAddress.sin_addr) <= 0) {
        std::cerr << "Invalid address/ Address not supported" << std::endl;
        return -1;
    }

    // sending connection request
    while(connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) { }
    std::cout << "Connected to FC" << std::endl;

    char buffer[1024] = {0};

    auto model = std::make_shared<genr>("genr");
    auto sim_model = std::make_shared<Simulator>(model, .0); //TODO: get time (Tl) from FC
    auto logger = std::make_shared<STDOUTLogger>(";");
    sim_model->setLogger(logger);

    std::string stream;

    while (true) {
        char buf[512];
        ssize_t n = read(clientSocket, buf, sizeof(buf));
        if (n <= 0) break;

        stream.append(buf, n);

        size_t newline;
        while ((newline = stream.find('\n')) != std::string::npos) {
            std::string line = stream.substr(0, newline);
            stream.erase(0, newline + 1);

            auto [event, time] = split_delim(line, ",");
            
            if(event == "init") {
                send_event("done", sim_model->Tn, clientSocket);
            } else if(event == "start") {
                sim_model->start(time);
            } else if(event == "transition") {
                sim_model->transition(time);
                send_event("done", sim_model->Tn, clientSocket);
            } else if (event == "collection") {
                sim_model->collection(time);
                // Port<int> out;
                // Component pseudo("psuedo");
                // out = pseudo.addInPort<int>("out");
                // out->propagate(sim_model->getComponent()->getOutPort("out"));
                // std::string value = std::to_string(out->getBag().back());
                
                // send_event(value, time, clientSocket);

                auto ports = sim_model->getComponent()->getOutPorts();

                for(const auto& port : ports) {
                    auto bytes = port->getBagAsBytes();
                    auto port_id = port->getId();
                    uint64_t size_payload = bytes.size();
                    uint64_t size_id = port_id.size();

                    send(clientSocket, &size_id, sizeof(size_id), 0); // header
                    send(clientSocket, port_id.data(), port_id.size(), 0);          // body
                    send(clientSocket, &size_payload, sizeof(size_payload), 0); // header
                    send(clientSocket, bytes.data(), bytes.size(), 0);          // body
                }

            } else if (event == "clear") {
                sim_model->clear();
            } else if (event == "stop") {
                sim_model->stop(time);
            }

        }
    }

    // closing socket
    close(clientSocket);

    return 0;
}