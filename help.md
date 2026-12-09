# CN Lab Cheat Sheet

Dec 9, 2026 · @Arjun ghadge

## Running any program

CN External PR + CVV is on Dec 9 in room 1307. Each program is in a file named after its experiment number (e.g. exp11\_calc\_server.cpp).

1. **Compile:** `g++ exp01_line_encoding.cpp -o a` then **run:** `./a`. For the chat programs (Exp 17, 18) add `-pthread`.
2. **Socket programs need two terminals.** Start the server (or first peer) first, then the client.
3. **"Address already in use" error?** Wait a few seconds or change the port number in *both* files.
4. **Two PCs instead of one?** In the client, replace `127.0.0.1` with the server PC's IP (get it from `ifconfig` / `ipconfig`).
5. **Wireshark demo for any socket program:**
   - Capture on **Loopback (lo)** for one PC, or on Ethernet/Wi-Fi for two PCs.
   - Start the capture *before* running the programs.
   - Filter: `tcp.port == 5000` (TCP programs), `udp.port == 6000` (UDP file), `udp.port == 7000` (UDP chat).
   - Right-click a packet → Follow → TCP/UDP Stream to show the data.
   - For Exp 4–8, send the codeword or frame text in the TCP hello client's message so it appears in the capture.

gh api "repos/Mistique707/CN\_lab/git/trees/main?recursive=1" --jq ".tree\[\].path"

## Code experiments: file, input, expected output

| Exp | File(s) | Type this | You should see |
| --- | --- | --- | --- |
| 1 Line encoding | exp01\_line\_encoding.cpp | 1011001 | Unipolar `+ 0 + + 0 0 +`, Polar `+ - + + - - +`, NRZ-I `+ + - + + + -`, AMI `+ 0 - + 0 0 -`, Manchester `-+ +- -+ -+ +- +- -+`, Diff Manch `+- +- -+ +- +- +- -+` |
| 4 Hamming (ASCII) | exp04\_hamming\_ascii.cpp | A, then 00101001001 | Codeword 00100001001; "Error at position 5 → corrected"; character A |
| 5 CRC | exp05\_crc.cpp | 11100110, 11001, then 111001100110 | CRC 0110; remainder 0000 → No error (change last bit → 0001 → Error detected) |
| 6 Stop-and-Wait | exp06\_stop\_and\_wait.cpp | 5, 2, 3 | Frame 2 lost → resent; frame 3's ACK lost → resent, duplicate discarded |
| 7 & 8 GBN / SR | exp07\_08\_gobackn\_selective\_repeat.cpp | 8, 4, 5 | GBN resends 5, 6, 7; SR resends only 5 |
| 11 Hello | exp11\_hello\_server + exp11\_hello\_client | — | "Client says: Hello from client" / "Server says: Hello from server" |
| 11 File (text/audio/video) | exp11\_file\_server + exp11\_file\_client | server: save name (e.g. got.mp4); client: file name (e.g. clip.mp4) | Same byte count printed on both sides |
| 11 Calculator | exp11\_calc\_server + exp11\_calc\_client | 12 + 5 (spaces around the operator) | Answer: 17.000000 |
| 11 Trig calculator | exp11\_trig\_server + exp11\_trig\_client | sin 30 | Answer: 0.500000 (tan 45 → 1.000000) |
| 12 UDP file | exp12\_udp\_file\_server + exp12\_udp\_file\_client | server: save name; client: file name | Same byte count on both sides; run once each for script, text, audio, video |
| 15 DNS lookup | exp15\_dns\_lookup.cpp | 1 then google.com, or 2 then 8.8.8.8 | IP list / domain name (offline: localhost ↔ 127.0.0.1) |
| 16 Packet analyser | exp16\_packet\_analyzer.cpp | capture.pcap (saved as **pcap**, not pcapng) | Ethernet MACs + type, IP version/TTL/protocol/IPs, TCP ports/seq/ack/flags or UDP ports/length |
| 17 TCP chat | exp17\_tcp\_chat\_server + exp17\_tcp\_chat\_client (×2 or more) | your name, then messages | Each message appears on the other clients as "Name: message" |
| 18 UDP chat | exp18\_udp\_chat.cpp (run 2 copies) | Copy 1: 7000, 127.0.0.1, 7001. Copy 2: 7001, 127.0.0.1, 7000 | "Friend: …" on the other side |

Prepare a small send.txt, an .mp3 and an .mp4 in the folder before the exam for the file-transfer demos.

## Exp 2. Small wired/wireless network + commands

**Wired (Packet Tracer):**

1. Place 1 switch (2960) + 3–4 PCs, connected with copper straight-through cables.
2. Each PC: Desktop → IP Configuration → 192.168.1.1, .2, .3… with mask 255.255.255.0.
3. `ping 192.168.1.2` from a PC's Command Prompt. The first packet may fail while ARP runs.

**Wireless (Packet Tracer):**

1. Add an Access Point or a WRT300N wireless router, plus laptops.
2. On each laptop: power off, swap the wired card for a WPC300N wireless card, power on.
3. On the AP: Config → Wireless → set the SSID (and WPA2 key if needed). Enter the same SSID and key on each laptop.
4. Give each laptop a unique IP (or use DHCP), then ping.

**Cables:** straight-through connects different devices (PC–switch). Crossover connects similar devices (PC–PC, switch–switch, PC–router).

| Command | Use |
| --- | --- |
| `ipconfig /all` / `ifconfig` | IP, mask, gateway, MAC, DNS |
| `ping <IP>` | Reachability via ICMP echo; shows RTT and TTL |
| `tracert` / `traceroute <host>` | Every hop to the destination (uses TTL) |
| `pathping <host>` | tracert + packet loss per hop (Windows) |
| `arp -a` | IP → MAC cache |
| `netstat -an` | Open ports and connections |
| `nbtstat -n` / `nbtstat -A <IP>` | NetBIOS names (Windows) |
| `nslookup <name>` | DNS name → IP |
| `route print` / `route -n` | Routing table |
| `nmap 192.168.1.0/24` | Hosts that are up and their open ports |

## Exp 3. Switch, router and VLAN configuration

**Setup:** 1 switch (2960) with PC1 and PC2 on ports fa0/1–2 (VLAN 10, 192.168.10.x) and PC3 and PC4 on fa0/3–4 (VLAN 20, 192.168.20.x). A router is connected to switch port g0/1.

**Switch:**

```
enable
configure terminal
hostname SW1
vlan 10
 name Sales
vlan 20
 name HR
exit
interface range fa0/1 - 2
 switchport mode access
 switchport access vlan 10
interface range fa0/3 - 4
 switchport mode access
 switchport access vlan 20
interface g0/1
 switchport mode trunk
end
show vlan brief
```

**Router (router-on-a-stick, so the VLANs can reach each other):**

```
enable
configure terminal
interface g0/0
 no shutdown
interface g0/0.10
 encapsulation dot1Q 10
 ip address 192.168.10.1 255.255.255.0
interface g0/0.20
 encapsulation dot1Q 20
 ip address 192.168.20.1 255.255.255.0
end
```

**PCs:** set the default gateway to 192.168.10.1 (VLAN 10) or 192.168.20.1 (VLAN 20).

**What to show:** before the router is set up, PC1 → PC2 pings (same VLAN) but PC1 → PC3 doesn't. After the router config, PC1 → PC3 works.

**Save:** `copy running-config startup-config`.

## Exp 9 & 10. OSPF and RIP

**Same topology for both:** 3 routers in a line, each with a switch + PC.

| Network | Address | Interfaces |
| --- | --- | --- |
| R1 LAN | 192.168.1.0/24 | R1 g0/0 = .1 |
| R2 LAN | 192.168.2.0/24 | R2 g0/0 = .1 |
| R3 LAN | 192.168.3.0/24 | R3 g0/0 = .1 |
| R1–R2 link | 10.0.0.0/30 | R1 = 10.0.0.1, R2 = 10.0.0.2 |
| R2–R3 link | 10.0.0.4/30 | R2 = 10.0.0.5, R3 = 10.0.0.6 |

Each PC's gateway is its router's .1 address. Router–router links use mask 255.255.255.252. On a serial link, add `clock rate 64000` on the DCE end.

**Interfaces (R1 shown; do the same on R2 and R3 with their own addresses):**

```
enable
configure terminal
interface g0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
interface s0/0/0
 ip address 10.0.0.1 255.255.255.252
 clock rate 64000
 no shutdown
exit
```

**Exp 9, OSPF** (each router lists its own networks with wildcard masks):

```
router ospf 1
 router-id 1.1.1.1
 network 192.168.1.0 0.0.0.255 area 0
 network 10.0.0.0 0.0.0.3 area 0
end
```

R2: router-id 2.2.2.2, then `network 192.168.2.0 0.0.0.255 area 0`, `network 10.0.0.0 0.0.0.3 area 0` and `network 10.0.0.4 0.0.0.3 area 0`. R3: router-id 3.3.3.3, `network 192.168.3.0 0.0.0.255 area 0` and `network 10.0.0.4 0.0.0.3 area 0`.

Verify: `show ip ospf neighbor` (state FULL), `show ip route` (routes marked **O**), then ping PC to PC.

**Exp 10, RIP** (each router lists its directly connected classful networks):

```
router rip
 version 2
 no auto-summary
 network 192.168.1.0
 network 10.0.0.0
end
```

R2: `network 192.168.2.0` and `network 10.0.0.0`. R3: `network 192.168.3.0` and `network 10.0.0.0`.

Verify: `show ip route` (routes marked **R**, e.g. \[120/2\] = administrative distance 120, 2 hops), then ping PC to PC.

## Exp 13. Wireshark: Ethernet, IP, TCP, UDP formats

**Steps:** pick the interface → start capture → make traffic (open a website, ping, run a socket program) → stop → type a filter → click a packet → expand each layer in the middle pane.

**Filters:** `tcp`, `udp`, `icmp`, `arp`, `dns`, `http`, `ip.addr == 192.168.1.5`, `tcp.port == 5000`, `tcp.flags.syn == 1`.

| Header | Size | Fields to point at |
| --- | --- | --- |
| Ethernet II | 14 B (+4 B CRC) | Destination MAC, Source MAC, Type (0x0800 IPv4, 0x0806 ARP) |
| IPv4 | 20–60 B | Version, Header length, Total length, ID, Flags/Fragment offset, TTL, Protocol (6 TCP, 17 UDP, 1 ICMP), Checksum, Source IP, Destination IP |
| TCP | 20–60 B | Src/Dst port, Sequence no., Ack no., Header length, Flags (SYN ACK FIN RST PSH URG), Window, Checksum, Urgent pointer |
| UDP | 8 B | Src port, Dst port, Length, Checksum |

**Things to show:**

- The 3-way handshake: SYN → SYN-ACK → ACK, with relative seq 0 → 1.
- Follow TCP Stream.
- A DNS query and its response.
- Statistics → Protocol Hierarchy.

**Wired vs wireless:** capture on the Ethernet interface vs the Wi-Fi interface. Wi-Fi frames still show up as Ethernet II (the card converts them) unless monitor mode is on.

## Exp 14. Subnetting

**Task:** split 192.168.1.0/24 into 4 subnets.

- 4 subnets need 2 borrowed bits (2² = 4), so the prefix becomes **/26**: mask **255.255.255.192**.
- Block size = 256 − 192 = 64 addresses per subnet.
- Usable hosts = 64 − 2 = **62** per subnet.

| Subnet | Network | Hosts | Broadcast |
| --- | --- | --- | --- |
| 1 | 192.168.1.0 | .1 – .62 | .63 |
| 2 | 192.168.1.64 | .65 – .126 | .127 |
| 3 | 192.168.1.128 | .129 – .190 | .191 |
| 4 | 192.168.1.192 | .193 – .254 | .255 |

**Packet Tracer:** router g0/0 = 192.168.1.1/26 (subnet 1), g0/1 = 192.168.1.65/26 (subnet 2). Each with `no shutdown`.

- Subnet 1 PCs: .2 and .3, mask 255.255.255.192, gateway .1.
- Subnet 2 PCs: .66 and .67, same mask, gateway .65.
- Ping inside a subnet, then across subnets. Both should work.
- Then give a PC a wrong mask or IP and show the ping fail. That's "testing the addressing scheme".

**Formulas:** subnets = 2^(borrowed bits); hosts = 2^(host bits) − 2; block size = 256 − last mask octet.

## One-line viva answers

| Exp | Likely question | Answer |
| --- | --- | --- |
| 1 | Why line encoding? Why Manchester? | Turns bits into signals and keeps sender/receiver clocks in sync. Manchester has a transition every bit (self-clocking), but needs double the bandwidth. |
| 1 | Unipolar vs polar vs bipolar? | One voltage (+, 0) / two (+, −) / three (+, 0, −). Bipolar AMI alternates the 1s, so it has no DC component. |
| 2 | Hub vs switch vs router? | Layer 1, sends to every port / layer 2, forwards by MAC / layer 3, forwards by IP between networks. |
| 2 | Which protocol does ping use? What is TTL? | ICMP. TTL is a hop limit, decreased by each router; tracert relies on it. |
| 3 | What is a VLAN? Access vs trunk port? | A logical broadcast domain on a switch. An access port carries one VLAN; a trunk carries many, tagged with 802.1Q. |
| 3 | How do VLANs communicate? | Through a router (router-on-a-stick sub-interfaces) or a layer-3 switch. |
| 4 | How many parity bits for 7-bit ASCII? | 4, because 2^r ≥ m + r + 1 → 16 ≥ 12. They sit at positions 1, 2, 4, 8, making an 11-bit codeword. |
| 4 | How is the error found? | Redo the parity checks; the failed check positions add up to the syndrome = position of the bad bit. Hamming distance 3 corrects 1 error. |
| 5 | How does CRC work? | Append (k−1) zeros, divide by the generator with XOR; the remainder is the CRC. The receiver gets remainder 0 if there's no error. |
| 6 | Why a 1-bit sequence number? | To tell a resent frame (after a lost ACK) from a new one, so duplicates are discarded. Efficiency = 1/(1+2a). |
| 7 | Go-Back-N on a lost frame? | Resends the lost frame and every frame after it. Receiver window = 1, cumulative ACKs, max window 2^m − 1. |
| 8 | Selective Repeat on a lost frame? | Resends only the lost frame; the receiver buffers out-of-order frames. Max window 2^(m−1). |
| 9 | What is OSPF? | Link-state routing using Dijkstra (SPF). Metric is cost = 100 Mbps / bandwidth. Area 0 is the backbone. AD 110. |
| 10 | What is RIP? | Distance-vector routing using Bellman–Ford. Metric is hop count, max 15. Updates every 30 s. AD 120. UDP 520. |
| 11 | Socket call order? | Server: socket → bind → listen → accept → recv/send → close. Client: socket → connect → send/recv → close. |
| 11 | Where is the 3-way handshake? | Inside connect() / accept(): SYN, SYN-ACK, ACK. |
| 11 | Why binary mode for audio/video? | So no bytes get changed; the file arrives identical. |
| 11 | Why convert degrees to radians? | C++ sin/cos/tan take radians: rad = deg × π / 180. |
| 12 | How does UDP differ in code? | SOCK\_DGRAM; no listen/accept/connect; sendto/recvfrom carry the address. An empty datagram marks the end of the file. |
| 12 | TCP vs UDP? | Connection-oriented, reliable, ordered, 20 B header vs connectionless, no guarantees, fast, 8 B header. |
| 13 | Capture filter vs display filter? | A capture filter decides what gets recorded; a display filter only hides/shows what's already captured. |
| 14 | Why subtract 2 from the host count? | The network ID and broadcast address can't be assigned to hosts. |
| 15 | What is DNS? | Translates names ↔ IPs. UDP port 53. A record = name → IP; PTR record = IP → name (reverse lookup). |
| 16 | Why is get16 written as (p\[0\] << 8) \| p\[1\]? | Network byte order is big-endian (high byte first). |
| 17 | Why threads in the chat server? | recv/accept block; a thread per client serves many clients at once. A mutex protects the shared client list. |
| 18 | Why is the UDP chat peer-to-peer? | Both sides run the same program, each binding its own port and sending to the other's. There is no server. |
