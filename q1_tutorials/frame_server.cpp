// frame_server.cpp - length-prefixed messages: replies with the message in UPPERCASE (Tutorial 6)
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include "net.hpp"

int main(int argc, char** argv) {
  const char* port = (argc > 1) ? argv[1] : "5001";
  try {
    net::Runtime runtime;
    net::Socket listener = net::tcp_listen(port);
    std::cout << "Frame server on port " << port << std::endl;

    for (;;) {
      net::Socket client(accept(listener.get(), nullptr, nullptr));
      if (!client.valid()) continue;

      std::string msg;
      // recv_msg reads the 4-byte length first, then exactly that many bytes
      while (net::recv_msg(client.get(), msg)) {
        std::cout << "Got " << msg.size() << " bytes" << std::endl;
        std::string reply = msg;
        std::transform(reply.begin(), reply.end(), reply.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
        if (!net::send_msg(client.get(), reply)) break;
      }
      std::cout << "Client closed." << std::endl;
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
