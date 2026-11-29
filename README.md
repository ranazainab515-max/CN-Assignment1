# Tutorial 4 (echo) + Tutorial 5 (web server) + 10.1.4 (web server with threads)

Windows, MSYS2 UCRT64:
    g++ -std=c++17 -Wall -Wextra -o echo_server.exe echo_server.cpp -lws2_32
    g++ -std=c++17 -Wall -Wextra -o echo_client.exe echo_client.cpp -lws2_32
    g++ -std=c++17 -Wall -Wextra -o web_server.exe web_server.cpp -lws2_32
    g++ -std=c++17 -Wall -Wextra -o web_server_threads.exe web_server_threads.cpp -lws2_32

Note: echo_client.cpp in the manual has a broken line and missing closing braces (PDF copy). Fixed here.
