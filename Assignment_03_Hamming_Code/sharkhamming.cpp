
#include <iostream>
#include <vector>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice;
    cout << "\n1. Sender\n2. Receiver\nEnter choice: ";
    cin >> choice;

    SOCKET s, client;
    sockaddr_in server;

    switch(choice) {

    // ================= SENDER =================
    case 1: {
        int k, p = 0;

        cout << "Enter number of data bits: ";
        cin >> k;

        while ((1 << p) < k + p + 1)
            p++;

        int total = k + p;
        vector<int> a(total + 1, 0);

        cout << "Enter " << k << " data bits: ";

        int data;
        for(int i = 1; i <= total; i++) {
            if(i & (i - 1)) {
                cin >> data;
                a[i] = data;
            }
        }

        // Generate parity bits
        for(int i = 0; i < p; i++) {
            int pos = 1 << i;
            int parity = 0;

            for(int j = 1; j <= total; j++) {
                if((j & pos) && j != pos)
                    parity ^= a[j];
            }

            a[pos] = parity;
        }

        char buffer[1024] = {};
        buffer[0] = k;

        cout << "Generated Hamming code: ";

        for(int i = 1; i <= total; i++) {
            buffer[i] = a[i] + '0';
            cout << a[i];
        }

        // Introduce error at position 5 (if available)
        int errorPos = (total >= 5) ? 5 : 1;
        a[errorPos] ^= 1;
        buffer[errorPos] = a[errorPos] + '0';

        cout << "\nSending corrupted data: ";
        for(int i = 1; i <= total; i++)
            cout << buffer[i];
        cout << endl;

        s = socket(AF_INET, SOCK_STREAM, 0);

        server.sin_family = AF_INET;
        server.sin_port = htons(8080);
        server.sin_addr.s_addr = inet_addr("127.0.0.1");

        if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
            cout << "Connection failed!" << endl;
            closesocket(s);
            break;
        }

        send(s, buffer, total + 1, 0);

        cout << "Data sent successfully!" << endl;

        closesocket(s);
        break;
    }

    // ================= RECEIVER =================
    case 2: {
        s = socket(AF_INET, SOCK_STREAM, 0);

        server.sin_family = AF_INET;
        server.sin_port = htons(8080);
        server.sin_addr.s_addr = INADDR_ANY;

        bind(s, (sockaddr*)&server, sizeof(server));
        listen(s, 1);

        cout << "Waiting for data..." << endl;

        client = accept(s, NULL, NULL);

        if(client == INVALID_SOCKET) {
            cout << "Connection failed!" << endl;
            closesocket(s);
            break;
        }

        char buffer[1024] = {};
        int n = recv(client, buffer, sizeof(buffer), 0);

        if(n >= 2) {
            int k = (unsigned char)buffer[0];
            int p = 0;

            while((1 << p) < k + p + 1)
                p++;

            int total = k + p;

            if(n < total + 1) {
                cout << "Incomplete data received!" << endl;
            }
            else {
                vector<int> a(total + 1, 0);

                cout << "Received: ";
                for(int i = 1; i <= total; i++) {
                    a[i] = buffer[i] - '0';
                    cout << a[i];
                }

                // Calculate syndrome
                int error = 0;

                for(int i = 0; i < p; i++) {
                    int pos = 1 << i;
                    int parity = 0;

                    for(int j = 1; j <= total; j++) {
                        if(j & pos)
                            parity ^= a[j];
                    }

                    if(parity)
                        error += pos;
                }

                cout << "\nSyndrome: " << error;

                // Correct error
                if(error == 0)
                    cout << "\nNo error detected!" << endl;

                else if(error <= total) {
                    cout << "\nError at position: " << error << endl;
                    a[error] ^= 1;
                    cout << "Error corrected!" << endl;
                }
                else
                    cout << "\nError cannot be corrected!" << endl;

                cout << "Corrected code: ";
                for(int i = 1; i <= total; i++)
                    cout << a[i];

                cout << "\nOriginal data: ";
                for(int i = 1; i <= total; i++) {
                    if(i & (i - 1))
                        cout << a[i];
                }
                cout << endl;
            }
        }

        closesocket(client);
        closesocket(s);
        break;
    }

    default:
        cout << "Invalid choice!" << endl;
    }

    WSACleanup();
    return 0;
}

/*
COMPILE:
g++ sharkhamming.cpp -o sharkhamming.exe -lws2_32

RUN:
.\sharkhamming.exe

EXECUTION:
1. Open two terminals.
2. Terminal 1: Run program and select 2 (Receiver).
3. Terminal 2: Run program and select 1 (Sender).
4. Enter the number of data bits.
5. Enter the binary data.
6. Sender generates Hamming code and introduces an error.
7. Receiver detects and corrects the error.

WIRESHARK FILTER:
tcp.port == 8080
*/
