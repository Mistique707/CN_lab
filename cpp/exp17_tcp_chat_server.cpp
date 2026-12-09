#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;
#include <thread>
#include <mutex>

vector<int> clients;     // sockets of everyone connected
mutex m;                 // stops two threads changing the list at the same time

// one of these runs in its own thread for EACH client
void handleClient(int client_fd) {
    char buffer[1025];
    while (true) {
        int bytes = recv(client_fd, buffer, 1024, 0);
        if (bytes <= 0) break;                        // client left
        buffer[bytes] = '\0';
        cout << buffer << "\n";                       // show it on the server too

        // forward the message to every OTHER client
        m.lock();
        for (int other : clients)
            if (other != client_fd) send(other, buffer, bytes, 0);
        m.unlock();
    }
    // remove this client from the list
    m.lock();
    clients.erase(find(clients.begin(), clients.end(), client_fd));
    m.unlock();
    close(client_fd);
}

int main() {
    // 1-4. normal TCP server setup
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 10);
    cout << "Chat server running...\n";

    // 5. accept clients forever; give each one its own thread
    while (true) {
        int client_fd = accept(server_fd, NULL, NULL);
        cout << "New client joined\n";
        m.lock();
        clients.push_back(client_fd);
        m.unlock();
        thread t(handleClient, client_fd);
        t.detach();                                   // let it run on its own
    }
}
