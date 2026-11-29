# Q2 - Chat Server (Part 4)

Files:
- chat_server.cpp - the chat server (one thread + select, port 6000)
- net.hpp - portable socket layer (use the group's final copy from Hamna if it differs)

Build (Linux):
    g++ -std=c++17 -Wall -Wextra -o chat_server chat_server.cpp

Run:
    ./chat_server            (port 6000)
    ./chat_server 6001       (other port)

Test with nc in two more terminals:
    nc 127.0.0.1 6000

Commands: /nick NAME, /who, /quit

R9 stress test:
    (printf 'Hel'; sleep 2; printf 'lo\n') | nc 127.0.0.1 6000

## Windows (MSYS2 UCRT64)
    cd /c/Users/<name>/Downloads/q2_chat
    g++ -std=c++17 -Wall -Wextra -o chat_server.exe chat_server.cpp -lws2_32
    ./chat_server.exe

Clients (Command Prompt, after installing Nmap):
    ncat 127.0.0.1 6000

chat_server.exe in this folder is a ready Windows build (backup only).
