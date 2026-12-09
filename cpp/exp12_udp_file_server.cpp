#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;

int main() {
    // 1. Create a UDP socket (SOCK_DGRAM instead of SOCK_STREAM)
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Address: IPv4, port 6000, any IP of this machine
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(6000);
    addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind. No listen() or accept() in UDP: there is no connection
    bind(sock, (sockaddr*)&addr, sizeof(addr));

    string name;
    cout << "Save received file as: ";
    cin >> name;
    ofstream file(name, ios::binary);
    cout << "Waiting for file...\n";

    // 4. Receive datagrams until an EMPTY one arrives (the end marker)
    char buffer[1024];
    int total = 0;
    while (true) {
        int bytes = recvfrom(sock, buffer, sizeof(buffer), 0, NULL, NULL);
        if (bytes == 0) break;            // empty datagram = file finished
        file.write(buffer, bytes);
        total = total + bytes;
    }
    cout << "Received " << total << " bytes, saved as " << name << "\n";
    close(sock);
}
