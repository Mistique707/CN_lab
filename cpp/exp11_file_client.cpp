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
    string name;
    cout << "File to send (text, audio or video): ";
    cin >> name;

    // binary mode: send the bytes exactly as they are
    ifstream file(name, ios::binary);
    int total = 0;
    while (true) {
        file.read(buffer, sizeof(buffer));    // read up to 1024 bytes
        int bytes = file.gcount();            // how many were actually read
        if (bytes == 0) break;                // end of file
        send(sock, buffer, bytes, 0);
        total = total + bytes;
    }
    cout << "Sent " << total << " bytes\n";

    // 5. Close the socket
    close(sock);
}
