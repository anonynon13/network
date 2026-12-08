
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Send all bytes
bool sendAll(SOCKET s, const char* data, int size) {
    int sent = 0;
    while(sent < size) {
        int n = send(s, data + sent, size - sent, 0);
        if(n <= 0) return false;
        sent += n;
    }
    return true;
}

// Receive all bytes
bool recvAll(SOCKET s, char* data, int size) {
    int received = 0;
    while(received < size) {
        int n = recv(s, data + received, size - received, 0);
        if(n <= 0) return false;
        received += n;
    }
    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice;
    cout << "\n1. Sender\n2. Receiver\nEnter choice: ";
    cin >> choice;

    SOCKET s, c;
    sockaddr_in addr{};

    switch(choice) {

    // =============== SENDER ===============
    case 1: {
        string path;

        cout << "Enter file path: ";
        cin.ignore();
        getline(cin, path);

        ifstream file(path, ios::binary | ios::ate);

        if(!file) {
            cout << "File not found!";
            break;
        }

        unsigned long long size = file.tellg();
        file.seekg(0);

        size_t pos = path.find_last_of("\\/");
        string name = path.substr(pos == string::npos ? 0 : pos+1);

        s = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(7070);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        if(connect(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
            cout << "Connection failed!";
            closesocket(s);
            break;
        }

        int len = name.size();

        sendAll(s, (char*)&len, sizeof(len));
        sendAll(s, name.c_str(), len);
        sendAll(s, (char*)&size, sizeof(size));

        char buffer[4096];

        while(file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
            if(!sendAll(s, buffer, (int)file.gcount())) {
                cout << "Transfer failed!";
                break;
            }
        }

        cout << "\nFile sent successfully!";
        cout << "\nFile: " << name;
        cout << "\nSize: " << size << " bytes";

        closesocket(s);
        break;
    }

    // =============== RECEIVER ===============
    case 2: {
        s = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(7070);
        addr.sin_addr.s_addr = INADDR_ANY;

        if(bind(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
            cout << "Bind failed!";
            closesocket(s);
            break;
        }

        listen(s, 1);

        cout << "Waiting for sender...\n";

        c = accept(s, NULL, NULL);

        if(c == INVALID_SOCKET) {
            cout << "Connection failed!";
            closesocket(s);
            break;
        }

        int len;
        unsigned long long size;

        if(!recvAll(c, (char*)&len, sizeof(len)) ||
           len <= 0 || len > 255) {
            cout << "Invalid file information!";
            closesocket(c);
            closesocket(s);
            break;
        }

        string name(len, '\0');

        if(!recvAll(c, &name[0], len) ||
           !recvAll(c, (char*)&size, sizeof(size))) {
            cout << "Failed to receive file information!";
            closesocket(c);
            closesocket(s);
            break;
        }

        // Save received file
        ofstream file("received_" + name, ios::binary);

        if(!file) {
            cout << "Cannot create file!";
            closesocket(c);
            closesocket(s);
            break;
        }

        char buffer[4096];
        unsigned long long received = 0;

        while(received < size) {
            int chunk = (int)min((unsigned long long)sizeof(buffer),
                                 size - received);

            if(!recvAll(c, buffer, chunk)) {
                cout << "Transfer interrupted!";
                break;
            }

            file.write(buffer, chunk);
            received += chunk;
        }

        file.close();

        if(received == size) {
            cout << "\nFile received successfully!";
            cout << "\nSaved as: received_" << name;
            cout << "\nSize: " << received << " bytes";
        }

        closesocket(c);
        closesocket(s);
        break;
    }

    default:
        cout << "Invalid choice!";
    }

    WSACleanup();
    return 0;
}

/*
COMPILE:
g++ tcpav.cpp -o tcpav.exe -lws2_32

RUN:
.\tcpav.exe

EXECUTION:
1. Open two terminals.
2. Run Receiver first (select 2).
3. Run Sender (select 1).
4. Enter the audio/video file path.
5. Receiver saves the file with received_ prefix.

WIRESHARK FILTER:
tcp.port == 7070
*/
