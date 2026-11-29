// frame_client.cpp - sends ALL messages first, then reads the replies (Tutorial 6)
// Usage: frame_client <host> <port> msg1 msg2 msg3 ...
#include <iostream>
#include <string>
#include "net.hpp"

int main(int argc, char** argv) {
  if (argc < 4) {
    std::cerr << "Usage: frame_client <host> <port> <message> [message ...]\n";
    return 1;
  }
  try {
    net::Runtime runtime;
    net::Socket s = net::tcp_connect(argv[1], argv[2]);

    // Send every message back-to-back, without waiting for any reply.
    for (int i = 3; i < argc; ++i) {
      if (!net::send_msg(s.get(), argv[i])) {
        std::cerr << "send failed\n";
        return 1;
      }
    }

    // Now read one reply for each message we sent.
    for (int i = 3; i < argc; ++i) {
      std::string reply;
      if (!net::recv_msg(s.get(), reply)) {
        std::cerr << "connection closed early\n";
        return 1;
      }
      std::cout << "Reply: " << reply << std::endl;
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
