#include <bits/stdc++.h>
using namespace std;

// Reads a .pcap file saved from Wireshark and prints the
// Ethernet, IP, TCP and UDP header fields of every packet.

// network byte order = big-endian: first byte is the high byte
int get16(unsigned char* p) { return (p[0] << 8) | p[1]; }
unsigned int get32(unsigned char* p) {
    return ((unsigned)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
}

int main() {
    string name;
    cout << "pcap file: ";
    cin >> name;
    ifstream f(name, ios::binary);

    // 1. skip the 24-byte pcap file header
    unsigned char fileHeader[24];
    f.read((char*)fileHeader, 24);

    // 2. every packet = 16-byte record header + the packet bytes
    unsigned char rec[16];
    int count = 0;
    while (f.read((char*)rec, 16)) {
        int len = rec[8] | (rec[9] << 8) | (rec[10] << 16) | (rec[11] << 24);   // captured length
        vector<unsigned char> pkt(len);
        f.read((char*)pkt.data(), len);
        unsigned char* p = pkt.data();
        printf("\n===== Packet %d (%d bytes) =====\n", ++count, len);

        // 3. ETHERNET header: dest MAC (6) + source MAC (6) + type (2) = 14 bytes
        printf("Ethernet: dst MAC %02x:%02x:%02x:%02x:%02x:%02x  src MAC %02x:%02x:%02x:%02x:%02x:%02x\n",
               p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11]);
        int type = get16(p + 12);
        printf("          type 0x%04x %s\n", type, type == 0x0800 ? "(IPv4)" : "");
        if (type != 0x0800) continue;                  // only IPv4 below

        // 4. IP header starts after Ethernet
        unsigned char* ip = p + 14;
        int version = ip[0] >> 4;                      // high 4 bits
        int ipHeaderLen = (ip[0] & 0x0F) * 4;          // low 4 bits x 4 bytes
        int protocol = ip[9];
        printf("IP: version %d, header %d bytes, total length %d, TTL %d, protocol %d\n",
               version, ipHeaderLen, get16(ip + 2), ip[8], protocol);
        printf("    src %d.%d.%d.%d -> dst %d.%d.%d.%d\n",
               ip[12], ip[13], ip[14], ip[15], ip[16], ip[17], ip[18], ip[19]);

        // 5. TCP or UDP header starts after the IP header
        unsigned char* t = ip + ipHeaderLen;
        if (protocol == 6) {
            int flags = t[13];
            printf("TCP: src port %d, dst port %d, seq %u, ack %u, header %d bytes, window %d\n",
                   get16(t), get16(t + 2), get32(t + 4), get32(t + 8), (t[12] >> 4) * 4, get16(t + 14));
            printf("     flags: %s%s%s%s%s\n", flags & 0x02 ? "SYN " : "", flags & 0x10 ? "ACK " : "",
                   flags & 0x01 ? "FIN " : "", flags & 0x08 ? "PSH " : "", flags & 0x04 ? "RST " : "");
        } else if (protocol == 17) {
            printf("UDP: src port %d, dst port %d, length %d, checksum 0x%04x\n",
                   get16(t), get16(t + 2), get16(t + 4), get16(t + 6));
        }
    }
    cout << "\nTotal packets: " << count << "\n";
}
