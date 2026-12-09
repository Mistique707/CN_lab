#include <iostream>
#include <string>
#include <netdb.h>       // gethostbyname(), gethostbyaddr()
#include <arpa/inet.h>   // inet_ntoa(), inet_pton()
using namespace std;

int main() {
    int choice;
    cout << "1. Domain name -> IP\n2. IP -> Domain name\nChoice: ";
    cin >> choice;

    if (choice == 1) {
        string name;
        cout << "Enter domain (e.g. google.com): ";
        cin >> name;

        // ask DNS for this name
        hostent* host = gethostbyname(name.c_str());
        if (host == NULL) { cout << "Not found\n"; return 0; }

        cout << "Official name: " << host->h_name << "\n";
        // a name can have several IPs; the list ends with NULL
        for (int i = 0; host->h_addr_list[i] != NULL; i++) {
            in_addr* ip = (in_addr*) host->h_addr_list[i];
            cout << "IP address: " << inet_ntoa(*ip) << "\n";
        }
    } else {
        string ipText;
        cout << "Enter IP (e.g. 8.8.8.8): ";
        cin >> ipText;

        in_addr ip;
        inet_pton(AF_INET, ipText.c_str(), &ip);          // text -> binary IP

        // reverse lookup: ask DNS which name has this IP
        hostent* host = gethostbyaddr(&ip, sizeof(ip), AF_INET);
        if (host == NULL) { cout << "No name found\n"; return 0; }
        cout << "Domain name: " << host->h_name << "\n";
    }
}
