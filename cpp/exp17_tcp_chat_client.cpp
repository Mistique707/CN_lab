#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;
#include <thread>

// runs in a second thread: keeps printing whatever arrives
void receiveMessages(int sock) {
    char buffer[1025];
    while (true) {
        int bytes = recv(sock, buffer, 1024, 0);
        if (bytes <= 0) break;
        buffer[bytes] = '\0';
        cout << buffer << "\n";
    }
}

int main() {
    // 1-3. normal TCP client setup
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    connect(sock, (sockaddr*)&server, sizeof(server));

    string name;
    cout << "Your name: ";
    getline(cin, name);

    // 4. thread 2 receives, so we can type and receive at the same time
    thread t(receiveMessages, sock);
    t.detach();

    // 5. main thread: read what you type and send it
    string msg;
    while (getline(cin, msg)) {
        string full = name + ": " + msg;
        send(sock, full.c_str(), full.size(), 0);
    }
    close(sock);
}
