#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;

int main() {
    // 1. Create a TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Server address: IPv4, port 5000, IP 127.0.0.1 (this same computer)
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // 3. Connect to the server (3-way handshake happens here)
    connect(sock, (sockaddr*)&server, sizeof(server));
    char buffer[1024] = {0};

    // 4. Talk to the server
    string expr;
    cout << "Enter function and angle in degrees (like sin 30): ";
    getline(cin, expr);
    send(sock, expr.c_str(), expr.size(), 0);

    recv(sock, buffer, sizeof(buffer), 0);
    cout << "Answer: " << buffer << "\n";

    // 5. Close the socket
    close(sock);
}
