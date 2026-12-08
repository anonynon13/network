#include <iostream>
#include <fstream>
using namespace std;

int main() {
    string file;
    int ch, count = 0;
    unsigned char h[24], r[16], p[65536];

    cout << "PCAP file & choice (1:Eth 2:IP 3:TCP 4:UDP 5:All): ";
    cin >> file >> ch;

    ifstream f(file, ios::binary);
    f.read((char*)h, 24);
    bool le = h[0] == 0xd4;

    auto n16 = [&](unsigned char* b) { return le ? b[0] | (b[1] << 8) : (b[0] << 8) | b[1]; };
    auto n32 = [&](unsigned char* b) {
        return le ? b[0] | (b[1] << 8) | (b[2] << 16) | ((unsigned)b[3] << 24)
                  : ((unsigned)b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
    };

    while (f.read((char*)r, 16)) {
        unsigned n = n32(r + 8);
        if (!f.read((char*)p, n)) break;

        if (ch == 1 || ch == 5) {
            cout << "\nEth Src: " << hex;
            for (int i = 6; i < 12; i++) cout << (int)p[i] << " ";
            cout << "| Dst: ";
            for (int i = 0; i < 6; i++) cout << (int)p[i] << " ";
            cout << dec;
        }

        if ((p[12] << 8 | p[13]) != 0x0800) continue; // IPv4 check
        int off = 14 + (p[14] & 15) * 4;

        if (ch == 2 || ch == 5)
            cout << "\nIP Src: " << (int)p[26] << "." << (int)p[27] << "." << (int)p[28] << "." << (int)p[29]
                 << " | Dst: " << (int)p[30] << "." << (int)p[31] << "." << (int)p[32] << "." << (int)p[33]
                 << " | TTL: " << (int)p[22];

        if ((p[23] == 6 && (ch == 3 || ch == 5)) || (p[23] == 17 && (ch == 4 || ch == 5)))
            cout << (p[23] == 6 ? "\nTCP" : "\nUDP") << " Src Port: " << n16(p + off) << " | Dst Port: " << n16(p + off + 2);

        count++;
    }
    cout << "\nPackets processed: " << count << "\n";
}
