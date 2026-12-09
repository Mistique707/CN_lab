#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;
#include <thread>

// runs in a second thread: keeps printing whatever arrives
void receiveMessages(int sock) {
    char buffer[1025];
    while (true) {
        int bytes = recvfrom(sock, buffer, 1024, 0, NULL, NULL);
        buffer[bytes] = '\0';
        cout << "Friend: " << buffer << "\n";
    }
}

int main() {
    int myPort, friendPort;
    string friendIP;
    cout << "My port: ";        cin >> myPort;
    cout << "Friend's IP: ";    cin >> friendIP;
    cout << "Friend's port: ";  cin >> friendPort;
    cin.ignore();                                     // skip the leftover Enter

    // 1. UDP socket, bound to MY port so the friend can reach me
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in me{};
    me.sin_family = AF_INET;
    me.sin_port = htons(myPort);
    me.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (sockaddr*)&me, sizeof(me));

    // 2. friend's address (used by sendto)
    sockaddr_in buddy{};
    buddy.sin_family = AF_INET;
    buddy.sin_port = htons(friendPort);
    inet_pton(AF_INET, friendIP.c_str(), &buddy.sin_addr);

    // 3. thread 2 receives
    thread t(receiveMessages, sock);
    t.detach();

    // 4. main thread sends what you type
    cout << "Start chatting:\n";
    string msg;
    while (getline(cin, msg))
        sendto(sock, msg.c_str(), msg.size(), 0, (sockaddr*)&buddy, sizeof(buddy));
    close(sock);
}
