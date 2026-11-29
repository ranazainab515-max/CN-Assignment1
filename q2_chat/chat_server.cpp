// chat_server.cpp - multi-user chat server, one thread + select() (Section 11)
// Usage: chat_server [port]      default port 6000
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include "net.hpp"

const size_t MAX_CLIENTS = 60;    // R1
const size_t MAX_LINE    = 1024;  // longest line we accept
const size_t MAX_NAME    = 16;    // R5

struct Client {
  net::Socket sock;
  std::string name;
  std::string inbuf;        // bytes that arrived but are not a full line yet (R9)
  bool closed = false;      // true = remove this client after this round
  bool announced = false;   // true = others were told "joined"
};

std::vector<Client> clients;
int next_user_number = 1;

// ---------- small helpers ----------

// Send one line to one client. If it fails, mark the client as closed.
void send_line(Client& c, const std::string& text) {
  if (c.closed) return;
  std::string line = text + "\n";
  if (!net::send_all(c.sock.get(), line.data(), line.size())) c.closed = true;
}

// Send one line to every client except "skip" (nullptr = send to everyone).
void broadcast(const std::string& text, const Client* skip) {
  for (auto& c : clients)
    if (&c != skip && c.announced) send_line(c, text);
}

bool name_in_use(const std::string& name) {
  for (const auto& c : clients)
    if (!c.closed && c.name == name) return true;
  return false;
}

// R5: 1 to 16 characters, only letters, digits or _
bool valid_name(const std::string& name) {
  if (name.empty() || name.size() > MAX_NAME) return false;
  for (unsigned char ch : name)
    if (!std::isalnum(ch) && ch != '_') return false;
  return true;
}

// R3: user1, user2, ... (skip a number if someone already took that name)
std::string make_default_name() {
  std::string name;
  do { name = "user" + std::to_string(next_user_number++); } while (name_in_use(name));
  return name;
}

// ---------- one complete line from a client ----------

void handle_line(Client& c, const std::string& line) {
  if (line.empty()) return;

  if (line == "/quit") {                                         // R7
    send_line(c, "Bye");
    c.closed = true;
    return;
  }

  if (line == "/who") {                                          // R6
    std::vector<const Client*> list;
    for (const auto& other : clients)
      if (!other.closed) list.push_back(&other);
    std::sort(list.begin(), list.end(), [](const Client* a, const Client* b) {
      return a->sock.get() < b->sock.get();                     // order follows the socket numbers
    });
    std::string answer = "Users:";
    for (const Client* other : list) answer += " " + other->name;
    send_line(c, answer);
    return;
  }

  if (line.rfind("/nick", 0) == 0) {                            // R5
    if (line.size() < 7 || line[5] != ' ') {
      send_line(c, "Error: use /nick NAME");
      return;
    }
    std::string new_name = line.substr(6);
    if (!valid_name(new_name)) {
      send_line(c, "Error: a name has 1 to 16 letters, digits or _");
      return;
    }
    if (new_name == c.name) return;                             // same name, nothing to do
    if (name_in_use(new_name)) {
      send_line(c, "Error: that name is in use");
      return;
    }
    std::string old_name = c.name;
    c.name = new_name;
    broadcast(old_name + " is now " + new_name, nullptr);       // everyone, also the sender
    return;
  }

  if (line[0] == '/') {
    send_line(c, "Error: unknown command. Use /nick NAME, /who or /quit");
    return;
  }

  broadcast(c.name + ": " + line, &c);                          // R4: all others, not the sender
}

// ---------- new bytes from a client (R9) ----------

void handle_data(Client& c, const char* data, size_t n) {
  c.inbuf.append(data, n);

  // Take out every complete line. Keep the rest for the next recv().
  size_t pos;
  while (!c.closed && (pos = c.inbuf.find('\n')) != std::string::npos) {
    std::string line = c.inbuf.substr(0, pos);
    c.inbuf.erase(0, pos + 1);
    if (!line.empty() && line.back() == '\r') line.pop_back();   // accept \r\n (telnet, ncat)
    if (line.size() > MAX_LINE) {
      send_line(c, "Error: line too long (max 1024 bytes)");
      continue;
    }
    handle_line(c, line);
  }

  // A very long line without \n: throw it away so the buffer cannot grow forever.
  if (c.inbuf.size() > MAX_LINE) {
    c.inbuf.clear();
    send_line(c, "Error: line too long (max 1024 bytes)");
  }
}

// ---------- remove closed clients and tell the others (R8) ----------

void remove_closed_clients() {
  // Telling others "X left" can make another send fail, so repeat until nothing changes.
  bool removed_someone = true;
  while (removed_someone) {
    removed_someone = false;
    for (size_t i = 0; i < clients.size(); ++i) {
      if (!clients[i].closed) continue;
      std::string name = clients[i].name;
      bool was_announced = clients[i].announced;
      clients.erase(clients.begin() + static_cast<long>(i));    // closes the socket
      std::cout << name << " left. Clients: " << clients.size() << std::endl;
      if (was_announced) broadcast(name + " left", nullptr);
      removed_someone = true;
      break;                                                    // the vector changed, start again
    }
  }
}

// ---------- main loop ----------

int main(int argc, char** argv) {
  const char* port = (argc > 1) ? argv[1] : "6000";
  try {
    net::Runtime runtime;
    net::Socket listener = net::tcp_listen(port);
    std::cout << "Chat server on port " << port << std::endl;

    for (;;) {
      // 1. Build the set: listener + all clients
      fd_set readable;
      FD_ZERO(&readable);
      FD_SET(listener.get(), &readable);
      socket_t highest = listener.get();
      for (const auto& c : clients) {
        FD_SET(c.sock.get(), &readable);
        if (c.sock.get() > highest) highest = c.sock.get();
      }

      // 2. Wait until something happens (R2: one thread, select)
      if (select(static_cast<int>(highest + 1), &readable, nullptr, nullptr, nullptr) < 0)
        net::fail("select");

      // 3. New client?
      if (FD_ISSET(listener.get(), &readable)) {
        net::Socket s(accept(listener.get(), nullptr, nullptr));
        if (s.valid()) {
          if (clients.size() >= MAX_CLIENTS) {                  // R1
            const char* full = "Error: server is full\n";
            net::send_all(s.get(), full, std::char_traits<char>::length(full));
          } else {                                              // s closes itself if not added
            Client c;
            c.sock = std::move(s);
            c.name = make_default_name();                       // R3
            clients.push_back(std::move(c));
            Client& added = clients.back();
            send_line(added, "Welcome " + added.name + ". Commands: /nick NAME, /who, /quit");
            broadcast(added.name + " joined", &added);          // R8
            added.announced = true;
            std::cout << added.name << " joined. Clients: " << clients.size() << std::endl;
          }
        }
      }

      // 4. Data from clients?
      for (auto& c : clients) {
        if (c.closed || !FD_ISSET(c.sock.get(), &readable)) continue;
        char buf[1024];
        long long n = net::recv_some(c.sock.get(), buf, sizeof buf);
        if (n <= 0) { c.closed = true; continue; }              // client closed or error
        handle_data(c, buf, static_cast<size_t>(n));
      }

      // 5. Remove closed clients, tell the others
      remove_closed_clients();
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
