#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include "net.hpp"

int main(int argc, char** argv) {
    const char* host = argc > 1 ? argv[1] : "127.0.0.1";
    const char* port = argc > 2 ? argv[2] : "6000";
    try {
        net::Runtime runtime;
        net::Socket s = net::tcp_connect(host, port);
        std::atomic<bool> running{true};
        std::cout << "Connected to Chat Server.\n" << std::flush;
        std::thread receiver([&]() {
            char buf[4096];
            while (true) {
                auto n = net::recv_some(s.get(), buf, sizeof buf);
                if (n <= 0) break;
                std::cout.write(buf, n);
                std::cout.flush();
            }
            running = false;
            std::cout << "Disconnected from server.\n" << std::flush;
        });
        std::string line;
        while (running && std::getline(std::cin, line)) {
            if (!running) break;
            bool quit = line == "/quit";
            line += '\n';
            if (!net::send_all(s.get(), line.data(), line.size())) break;
            if (quit) break;
        }
        net::shutdown_send(s.get());
        receiver.join();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
