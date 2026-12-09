#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;

int main() {
    // 1. Create a UDP socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Server address: port 6000 on this computer
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(6000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    string name;
    cout << "File to send (script, text, audio or video): ";
    cin >> name;
    ifstream file(name, ios::binary);

    // 3. Send the file in 1024-byte pieces. No connect(): sendto() takes the address
    char buffer[1024];
    int total = 0;
    while (true) {
        file.read(buffer, sizeof(buffer));
        int bytes = file.gcount();
        if (bytes == 0) break;
        sendto(sock, buffer, bytes, 0, (sockaddr*)&server, sizeof(server));
        total = total + bytes;
        usleep(1000);                     // small pause so the receiver keeps up
    }

    // 4. Send an empty datagram to say "finished"
    sendto(sock, buffer, 0, 0, (sockaddr*)&server, sizeof(server));
    cout << "Sent " << total << " bytes\n";
    close(sock);
}
