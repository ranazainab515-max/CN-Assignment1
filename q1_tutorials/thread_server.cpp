// thread_server.cpp - echo server, one thread for each client (Tutorial 8)
#include <atomic>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include "net.hpp"

static std::mutex g_out;              // only one thread writes to std::cout at a time
static std::atomic<int> g_active{0};  // number of connected clients

static void log(const std::string& text) {
  std::lock_guard<std::mutex> lock(g_out);
  std::cout << text << std::endl;
}

// Change the counter and print it together, so the numbers come out in order.
static void count_and_log(int change, const std::string& text) {
  std::lock_guard<std::mutex> lock(g_out);
  g_active += change;
  std::cout << text << " Active clients: " << g_active << std::endl;
}

// Runs in its own thread. Echoes everything back until the client closes.
static void serve_client(net::Socket client, std::string who) {
  count_and_log(+1, "Client " + who + " connected.");

  char buf[1024];
  for (;;) {
    long long n = net::recv_some(client.get(), buf, sizeof buf);
    if (n <= 0) break;                                   // closed or error
    if (!net::send_all(client.get(), buf, static_cast<size_t>(n))) break;
  }

  count_and_log(-1, "Client " + who + " disconnected.");
}  // the Socket destructor closes the client socket here

int main(int argc, char** argv) {
  const char* port = (argc > 1) ? argv[1] : "5000";
  try {
    net::Runtime runtime;
    net::Socket listener = net::tcp_listen(port);
    log(std::string("Thread echo server on port ") + port);

    for (;;) {
      sockaddr_storage peer{};
      sock_len peer_len = sizeof peer;
      net::Socket client(accept(listener.get(),
                                reinterpret_cast<sockaddr*>(&peer), &peer_len));
      if (!client.valid()) continue;
      std::string who = net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len);
      // Give the socket to a new thread. std::move: the thread now owns it.
      std::thread(serve_client, std::move(client), who).detach();
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
