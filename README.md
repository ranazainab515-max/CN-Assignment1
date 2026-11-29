# Computer Networking – Assignment 1

Multi-user chat system in C++, built on top of a small cross-platform socket
layer (`net.hpp`). The same code compiles and runs on Windows (MinGW g++) and
on Linux / macOS – only `net.hpp` hides the platform differences, and there is
no `#ifdef` in the application programs.

Institute of Space Technology – Computer Science Department
Submitted to: Sir Farhan

## Group members

| Name | Reg. no | Work |
|------|---------|------|
| Hamna Altaf | 250201003 | Setup, Tutorials 1–3 (daytime, net.hpp), bonus |
| Sania Ashraf | 250201011 | Tutorials 4, 5 and Section 10.1.4 (echo, web server) |
| Zainab Shahbaz | 250201009 | Tutorials 6, 8, 9 (framing, threads, select) |
| Hassan Tariq | 250201051 | Task 2 chat server |
| Malaika Siddiqui | 250201063 | Task 2 chat client, testing, GitHub |

## Folder structure

```
.
├── net.hpp                 Portable socket layer (used by every program)
├── q1_tutorials/
│   ├── T1_T2_T3_daytime/   Daytime server & client, with and without net.hpp
│   ├── T4_echo/            Echo server & client
│   ├── T5_web/             Web server + www/ folder
│   ├── T6_frame/           Length-prefixed message framing
│   ├── T8_threads/         Echo server, one thread per client
│   ├── T9_select/          Echo server, one thread with select()
│   └── T10_web_threads/    Web server with threads
├── q2_chat/
│   ├── chat_server.cpp     Multi-user chat server (one thread + select)
│   └── chat_client.cpp     Chat client (two threads)
├── bonus/                  Script that shows a weakness of the daytime server
├── screenshots/            Output screenshots for every part
└── report.pdf              Full lab report
```

## How to build

All programs use `net.hpp`, so keep it in the same folder (or copy it in).

**Linux / macOS**

```
g++ -std=c++17 -Wall -Wextra -pthread -o chat_server chat_server.cpp
g++ -std=c++17 -Wall -Wextra -pthread -o chat_client chat_client.cpp
```

**Windows (MSYS2 / MinGW)**

```
g++ -std=c++17 -Wall -Wextra -o chat_server.exe chat_server.cpp -lws2_32
g++ -std=c++17 -Wall -Wextra -o chat_client.exe chat_client.cpp -lws2_32
```

The `#pragma comment` warning from `net.hpp` is harmless.

## How to run the chat

Start the server (default port 6000):

```
./chat_server
```

Open the client in two or more other terminals:

```
./chat_client 127.0.0.1 6000
```

If you do not have the client yet, any raw TCP tool works for testing:

```
nc 127.0.0.1 6000        # Linux / macOS
ncat 127.0.0.1 6000      # Windows (comes with Nmap)
```

## Chat commands

| Command | Meaning |
|---------|---------|
| `/nick NAME` | Change your name (1–16 letters, digits or `_`) |
| `/who` | List everyone online |
| `/quit` | Leave the chat |

Anything else you type is sent to all other users as `YourName: message`.

## What the server does (requirements)

- **R1** – up to 60 clients at the same time
- **R2** – one thread, `select()` watches all sockets
- **R3** – new clients are named `user1`, `user2`, …
- **R4** – a message goes to all other users, not back to the sender
- **R5** – `/nick`, name rules, and "that name is in use" error
- **R6** – `/who`
- **R7** – `/quit`
- **R8** – join / leave messages
- **R9** – a per-client buffer handles half lines and joined lines
- **R10** – the client shows incoming messages while you are typing
- **R11** – only `net.hpp` changes between Windows and Linux/macOS

## Bonus

`bonus/` shows that the single-threaded daytime server can be blocked by
clients that connect but never read. The threaded and `select()` servers
(Tutorial 8, 9 and the chat server) do not have this problem. Run it only
against your own server on `127.0.0.1`.
