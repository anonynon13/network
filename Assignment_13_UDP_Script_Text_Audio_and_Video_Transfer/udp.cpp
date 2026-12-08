
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(6060);

    int choice;
    cout << "1. Server\n2. Client\nChoice: ";
    cin >> choice;
    cin.ignore();

    char msg[1024];

    if (choice == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;
        bind(s, (sockaddr*)&addr, sizeof(addr));

        sockaddr_in client{};
        int len = sizeof(client);

        cout << "Waiting for message...\n";

        int n = recvfrom(s, msg, sizeof(msg) - 1, 0,
                         (sockaddr*)&client, &len);

        if (n > 0) {
            msg[n] = '\0';
            cout << "Client: " << msg << endl;

            const char reply[] = "Message received";
            sendto(s, reply, sizeof(reply), 0,
                   (sockaddr*)&client, len);
        }
    }
    else if (choice == 2) {
        char ip[50];

        cout << "Enter server IP: ";
        cin >> ip;
        cin.ignore();

        addr.sin_addr.s_addr = inet_addr(ip);

        cout << "Enter message: ";
        cin.getline(msg, sizeof(msg));

        sendto(s, msg, strlen(msg), 0,
               (sockaddr*)&addr, sizeof(addr));

        int len = sizeof(addr);
        int n = recvfrom(s, msg, sizeof(msg) - 1, 0,
                         (sockaddr*)&addr, &len);

        if (n > 0) {
            msg[n] = '\0';
            cout << "Server: " << msg << endl;
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}

// Compile: g++ udp.cpp -o udp.exe -lws2_32
// Run: .\udp.exe
