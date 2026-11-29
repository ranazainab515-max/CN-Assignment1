
# CN Assignment 1
Computer Networks Assignment 1: C++ socket programming tutorials (daytime, echo, web, threaded and select servers), a multi-user chat system, and a bonus server-crash script.
## Group Members
- Hamna
- Sania
- Zainab
- Hassan
- Malaika
## Folder Structure
- `q1_tutorials/` : Q1 tutorial programs from the manual (one folder per member)
- `q2_chat/` : Q2 multi-user chat system (`chat_server.cpp`, `chat_client.cpp`)
- `bonus/` : Bonus crash script (tested only on our local lab server)
- `screenshots/` : Output screenshots of all programs
- `report.pdf` : Final report
## Compile Commands
**Linux:**
```
g++ -std=c++17 -Wall -Wextra -pthread -o prog prog.cpp
```
**Windows (MinGW):**
```
g++ -std=c++17 -o prog.exe prog.cpp -lws2_32
```
## How to Run the Chat System
1. Start the server: `./chat_server` (port 6000)
2. Start a client: `./chat_client 127.0.0.1 6000`
3. Commands: `/nick NAME`, `/who`, `/quit`
