// select_server.cpp - echo server, one thread for many clients with select() (Tutorial 9)
#include <iostream>
#include <vector>
#include "net.hpp"

int main(int argc, char** argv) {
  const char* port = (argc > 1) ? argv[1] : "5000";
  try {
    net::Runtime runtime;
    net::Socket listener = net::tcp_listen(port);
    std::cout << "Select echo server on port " << port << std::endl;

    std::vector<net::Socket> clients;  // all connected clients

    for (;;) {
      // 1. Put the listener and all clients in one set
      fd_set readable;
      FD_ZERO(&readable);
      FD_SET(listener.get(), &readable);
      socket_t highest = listener.get();
      for (const auto& c : clients) {
        FD_SET(c.get(), &readable);
        if (c.get() > highest) highest = c.get();
      }

      // 2. Wait until at least one socket has something for us
      int ready = select(static_cast<int>(highest + 1), &readable, nullptr, nullptr, nullptr);
      if (ready < 0) net::fail("select");

      // 3. New client? Accept it (only if there is room in the set)
      if (FD_ISSET(listener.get(), &readable)) {
        net::Socket c(accept(listener.get(), nullptr, nullptr));
        if (c.valid()) {
          if (clients.size() + 1 < FD_SETSIZE) {
            clients.push_back(std::move(c));
            std::cout << "Client connected. Active clients: " << clients.size() << std::endl;
          }  // else: c goes out of scope and closes - server is full
        }
      }

      // 4. Data from a client? Echo it back
      for (auto& c : clients) {
        if (!FD_ISSET(c.get(), &readable)) continue;
        char buf[1024];
        long long n = net::recv_some(c.get(), buf, sizeof buf);
        if (n <= 0 || !net::send_all(c.get(), buf, static_cast<size_t>(n)))
          c.reset();  // closed or error: mark it for removal
      }

      // 5. Remove closed clients
      size_t before = clients.size();
      std::vector<net::Socket> still_open;
      for (auto& c : clients)
        if (c.valid()) still_open.push_back(std::move(c));
      clients = std::move(still_open);
      if (clients.size() != before)
        std::cout << "Client disconnected. Active clients: " << clients.size() << std::endl;
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
