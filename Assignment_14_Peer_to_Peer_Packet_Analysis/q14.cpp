#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdint>
#include <winsock2.h>
using namespace std;

const int PORT = 8080;
const int PKT_SIZE = 65536;

// Send all bytes
bool sendAll(SOCKET s, char* data, int len) {
    for (int n; len > 0; data += n, len -= n)
        if ((n = send(s, data, len, 0)) <= 0) return false;
    return true;
}

// Receive all bytes
bool recvAll(SOCKET s, char* data, int len) {
    for (int n; len > 0; data += n, len -= n)
        if ((n = recv(s, data, len, 0)) <= 0) return false;
    return true;
}

// Read a 4-byte value (le = little-endian, otherwise big-endian)
uint32_t read32(unsigned char* b, bool le) {
    if (le) return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24);
    return ((uint32_t)b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

// Read a 2-byte value in network byte order
int n16(unsigned char* b) {
    return (b[0] << 8) | b[1];
}

void printMac(unsigned char* b) {
    for (int i = 0; i < 6; i++)
        cout << hex << setw(2) << setfill('0') << (int)b[i] << (i == 5 ? "" : ":");
    cout << dec << setfill(' ');
}

void printIp(unsigned char* b) {
    cout << (int)b[0] << "." << (int)b[1] << "." << (int)b[2] << "." << (int)b[3];
}

// SENDER: reads packets from a PCAP file and sends them to the receiver
void sender() {
    string file, ip = "127.0.0.1";
    int mode;

    cout << "\n1. Same Computer (Loopback)\n2. Wired Network\n3. Wireless Network\nSelect connection: ";
    cin >> mode;

    if (mode == 2 || mode == 3) {
        cout << "Enter Receiver IP Address: ";
        cin >> ip;
    }
    else if (mode != 1) { cout << "Invalid choice!\n"; return; }

    cout << "Enter PCAP filename: ";
    cin >> file;

    ifstream f(file, ios::binary);
    if (!f) { cout << "PCAP file not found!\n"; return; }

    unsigned char h[24], r[16], p[PKT_SIZE];
    if (!f.read((char*)h, 24)) { cout << "Invalid PCAP file!\n"; return; }

    // The magic number gives the byte order; link type 1 means Ethernet
    uint32_t magic = read32(h, false);
    bool le = magic == 0xd4c3b2a1 || magic == 0x4d3cb2a1;
    bool be = magic == 0xa1b2c3d4 || magic == 0xa1b23c4d;
    if ((!le && !be) || read32(h + 20, le) != 1) {
        cout << "Unsupported PCAP format! Use Ethernet PCAP.\n";
        return;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start receiver first.\n";
        closesocket(s);
        return;
    }
    cout << "\nConnected to receiver!\n";

    // Each packet is sent as a 4-byte length followed by the packet bytes
    int count = 0;
    while (f.read((char*)r, 16)) {
        uint32_t n = read32(r + 8, le), len = htonl(n);
        if (n < 14 || n > PKT_SIZE || !f.read((char*)p, n)) break;
        if (!sendAll(s, (char*)&len, 4) || !sendAll(s, (char*)p, n)) break;
        count++;
    }

    uint32_t end = 0;   // length 0 tells the receiver there are no more packets
    sendAll(s, (char*)&end, 4);

    cout << "Packets sent: " << count << "\n";
    closesocket(s);
}

// RECEIVER: receives the packets and prints the selected headers
void receiver() {
    int ch;

    cout << "\n1. Ethernet\n2. IP\n3. TCP\n4. UDP\n5. All\nSelect packet format: ";
    cin >> ch;
    if (ch < 1 || ch > 5) { cout << "Invalid choice!\n"; return; }

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR || listen(server, 1) == SOCKET_ERROR) {
        cout << "Server setup failed!\n";
        closesocket(server);
        return;
    }

    cout << "\nWaiting for sender...\n";
    SOCKET s = accept(server, NULL, NULL);
    if (s == INVALID_SOCKET) { cout << "Connection failed!\n"; closesocket(server); return; }
    cout << "Sender connected!\n";

    unsigned char p[PKT_SIZE];
    uint32_t len, n;
    int count = 0;

    while (recvAll(s, (char*)&len, 4)) {
        n = ntohl(len);
        if (n < 14 || n > PKT_SIZE || !recvAll(s, (char*)p, n)) break;   // n == 0 is the end marker
        count++;

        // Ethernet Header (first 14 bytes)
        if (ch == 1 || ch == 5) {
            cout << "\n--- Ethernet Header ---\nDestination MAC: ";
            printMac(p);
            cout << "\nSource MAC: ";
            printMac(p + 6);
            cout << "\nEtherType: 0x" << hex << n16(p + 12) << dec << "\n";
        }

        // The remaining headers are printed only for IPv4 packets
        if (n < 34 || n16(p + 12) != 0x0800) continue;

        uint32_t ihl = (p[14] & 15) * 4, off = 14 + ihl;
        int protocol = p[23];
        if (ihl < 20 || n < off) continue;

        // IP Header
        if (ch == 2 || ch == 5) {
            cout << "\n--- IP Header ---\nSource IP: ";
            printIp(p + 26);
            cout << "\nDestination IP: ";
            printIp(p + 30);
            cout << "\nTTL: " << (int)p[22] << "\nProtocol: " << protocol << "\n";
        }

        // TCP Header (protocol 6)
        if ((ch == 3 || ch == 5) && protocol == 6 && n >= off + 20)
            cout << "\n--- TCP Header ---\nSource Port: " << n16(p + off)
                 << "\nDestination Port: " << n16(p + off + 2)
                 << "\nSequence Number: " << read32(p + off + 4, false)
                 << "\nAcknowledgment Number: " << read32(p + off + 8, false) << "\n";

        // UDP Header (protocol 17)
        if ((ch == 4 || ch == 5) && protocol == 17 && n >= off + 8)
            cout << "\n--- UDP Header ---\nSource Port: " << n16(p + off)
                 << "\nDestination Port: " << n16(p + off + 2)
                 << "\nUDP Length: " << n16(p + off + 4) << "\n";
    }

    cout << "\nPackets received: " << count << "\n";
    closesocket(s);
    closesocket(server);
}

// MAIN MENU
int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int ch;
    cout << "\n===== PACKET ANALYSIS =====\n1. Sender\n2. Receiver\nEnter choice: ";
    cin >> ch;

    if (ch == 1) sender();
    else if (ch == 2) receiver();
    else cout << "Invalid choice!\n";

    WSACleanup();
    return 0;
}

/*
COMPILE:
g++ q14.cpp -o q14.exe -lws2_32

RUN (two terminals in this folder, receiver first):

Terminal 1 - Receiver:
.\q14.exe
2            (Receiver)
5            (All; or 1 Ethernet, 2 IP, 3 TCP, 4 UDP)

Terminal 2 - Sender:
.\q14.exe
1            (Sender)
1            (Same Computer; or 2 Wired, 3 Wireless, then the receiver's IP address)
capture.pcap (an Ethernet .pcap file saved from Wireshark, kept in this folder)

WIRED / WIRELESS:
Connect both computers through Ethernet (wired) or Wi-Fi (wireless),
run the receiver on one and the sender on the other.

WIRESHARK FILTER (same computer: capture on "Adapter for loopback traffic capture"):
tcp.port == 8080
*/
