
#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Send all data
void sendAll(SOCKET s, char* data, int size) {
    int sent = 0;
    while (sent < size)
        sent += send(s, data + sent, size - sent, 0);
}

// Receive all data
void recvAll(SOCKET s, char* data, int size) {
    int received = 0;
    while (received < size) {
        int n = recv(s, data + received, size - received, 0);
        if (n <= 0) return;
        received += n;
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice;
    cout << "1. Server\n2. Client\nEnter choice: ";
    cin >> choice;

    SOCKET s, c;
    sockaddr_in addr;
    char op, name[100], buffer[1024];

    if (choice == 1) {
        // SERVER
        s = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(8080);
        addr.sin_addr.s_addr = INADDR_ANY;

        bind(s, (sockaddr*)&addr, sizeof(addr));
        listen(s, 5);

        cout << "Server waiting for client...\n";

        while (true) {
            c = accept(s, NULL, NULL);
            if (c == INVALID_SOCKET) break;

            recvAll(c, &op, 1);

            if (op == 'H') {
                recvAll(c, name, 100);

                cout << "Hello received from " << name << endl;

                char reply[200] = "Hello! Message received by server.";
                sendAll(c, reply, 200);
            }

            else if (op == 'F') {
                recvAll(c, name, 100);

                unsigned long long size;
                recvAll(c, (char*)&size, sizeof(size));

                // Save received file
                string filename = "received_";
                filename += name;

                ofstream file(filename, ios::binary);

                unsigned long long left = size;

                while (left > 0) {
                    int n = (left > 1024) ? 1024 : (int)left;

                    recvAll(c, buffer, n);
                    file.write(buffer, n);
                    left -= n;
                }

                file.close();

                cout << "File received: " << filename << endl;

                char reply[200] = "File received successfully!";
                sendAll(c, reply, 200);
            }

            closesocket(c);
        }

        closesocket(s);
    }

    else {
        // CLIENT
        int option;
        cout << "1. Send Hello\n2. Send File\nEnter choice: ";
        cin >> option;

        s = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(8080);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        if (connect(s, (sockaddr*)&addr, sizeof(addr)) != 0) {
            cout << "Connection failed\n";
            closesocket(s);
            WSACleanup();
            return 1;
        }

        if (option == 1) {
            op = 'H';
            sendAll(s, &op, 1);

            cout << "Enter your name: ";
            cin >> name;

            sendAll(s, name, 100);

            char reply[200] = {};
            recvAll(s, reply, 200);

            cout << "Server: " << reply << endl;
        }

        else if (option == 2) {
            string path;
            cout << "Enter file path: ";
            cin >> path;

            ifstream file(path, ios::binary | ios::ate);

            if (!file) {
                cout << "File not found\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }

            unsigned long long size = file.tellg();
            file.seekg(0);

            // Extract filename
            string filename = path.substr(path.find_last_of("/\\") == string::npos
                                  ? 0 : path.find_last_of("/\\") + 1);

            op = 'F';
            sendAll(s, &op, 1);

            memset(name, 0, 100);
            strncpy(name, filename.c_str(), 99);
            sendAll(s, name, 100);

            sendAll(s, (char*)&size, sizeof(size));

            while (file.read(buffer, 1024) || file.gcount() > 0) {
                sendAll(s, buffer, (int)file.gcount());
            }

            file.close();

            char reply[200] = {};
            recvAll(s, reply, 200);

            cout << "Server: " << reply << endl;
        }

        closesocket(s);
    }

    WSACleanup();
    return 0;
}

/*
=========================================================
FILE TRANSFER USING TCP SOCKETS (WINSOCK)

COMPILATION:

 g++ tcphelloftp.cpp -o tcphelloftp -lws2_32

=========================================================
RUNNING THE PROGRAM

STEP 1:
Open Terminal 1

Run:
.\tcphelloftp

Select:
1  (Server)

Output:
Server waiting for client...

=========================================================
STEP 2:
Open Terminal 2

Run:
.\tcphelloftp

Select:
2  (Client)

=========================================================
OPTION 1 : HELLO MESSAGE

Client Menu:
1. Send Hello
2. Send File

Enter:
1

Example:
Enter your name: Alice

Server Output:
Hello received from Alice

Client Output:
Server: Hello! Message received by server.

=========================================================
OPTION 2 : FILE TRANSFER

Client Menu:
1. Send Hello
2. Send File

Enter:
2

Example:
Enter file path:
C:\Users\Alice\Desktop\sample.txt

Client Output:
Server: File received successfully!

Server Output:
File received: received_sample.txt

The received file is stored in the same folder where
the server executable is running.

=========================================================
WIRESHARK FILTER

tcp.port == 8080

=========================================================
NOTES

1. Compile the program only once.

2. Open two terminals and run the executable
   in both terminals.

3. Start the Server first, then start the Client.

4. If recompiling, stop all running instances
   of exp10.exe first.

5. Communication uses:
   IP Address : 127.0.0.1 (localhost)
   Port       : 8080

=========================================================
*/