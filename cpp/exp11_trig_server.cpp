#include <bits/stdc++.h>
#include <arpa/inet.h>   // socket(), bind(), connect(), htons() ...
#include <unistd.h>      // close()
using namespace std;

int main() {
    // 1. Create a TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // (lets you restart the server straight away on the same port)
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 2. Address: IPv4, port 5000, any IP of this machine
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind the socket to that address
    bind(server_fd, (sockaddr*)&addr, sizeof(addr));

    // 4. Listen for clients
    listen(server_fd, 1);
    cout << "Waiting for client...\n";

    // 5. Accept a client (the 3-way handshake finishes here)
    int client_fd = accept(server_fd, NULL, NULL);
    cout << "Client connected\n";
    char buffer[1024] = {0};

    // 6. Talk to the client
    recv(client_fd, buffer, sizeof(buffer), 0);       // e.g. "sin 30"

    char func[10];
    double degrees;
    sscanf(buffer, "%s %lf", func, &degrees);          // split into function name and angle

    double radians = degrees * M_PI / 180;            // sin/cos/tan in C++ use radians
    string f = func;
    double result = 0;
    if (f == "sin") result = sin(radians);
    else if (f == "cos") result = cos(radians);
    else if (f == "tan") result = tan(radians);

    string reply = to_string(result);
    send(client_fd, reply.c_str(), reply.size(), 0);

    // 7. Close both sockets
    close(client_fd);
    close(server_fd);
}
