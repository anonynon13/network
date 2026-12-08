
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice, frames;
    cout << "\n1. Sender\n2. Receiver\nEnter choice: ";
    cin >> choice;

    SOCKET s, client;
    sockaddr_in server;

    switch(choice) {

    // ================= SENDER =================
    case 1: {
        cout << "Enter number of frames: ";
        cin >> frames;

        s = socket(AF_INET, SOCK_STREAM, 0);

        server.sin_family = AF_INET;
        server.sin_port = htons(8080);
        server.sin_addr.s_addr = inet_addr("127.0.0.1");

        if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
            cout << "Connection failed!" << endl;
            closesocket(s);
            break;
        }

        int seq = 0;
        int sent = 0;

        while(sent < frames) {
            cout << "\nSending Frame " << sent
                 << " Sequence: " << seq << endl;

            // Send frame
            send(s, (char*)&seq, sizeof(seq), 0);

            // Wait for ACK
            int ack;
            int n = recv(s, (char*)&ack, sizeof(ack), 0);

            if(n <= 0) {
                cout << "Connection lost!" << endl;
                break;
            }

            if(ack == seq) {
                cout << "ACK " << ack << " received!" << endl;
                sent++;
                seq = 1 - seq;
            }
            else {
                cout << "Wrong ACK! Retransmitting..." << endl;
            }
        }

        cout << "\nAll frames sent successfully!" << endl;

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

        cout << "Waiting for sender..." << endl;

        client = accept(s, NULL, NULL);

        if(client == INVALID_SOCKET) {
            cout << "Connection failed!" << endl;
            closesocket(s);
            break;
        }

        int expected = 0;
        int frame;

        while(true) {
            int n = recv(client, (char*)&frame, sizeof(frame), 0);

            if(n <= 0)
                break;

            cout << "\nReceived Frame: " << frame << endl;

            if(frame == expected) {
                cout << "Frame accepted!" << endl;
                expected = 1 - expected;
            }
            else {
                cout << "Duplicate frame discarded!" << endl;
            }

            // Send ACK for last correctly received frame
            int ack = 1 - expected;
            send(client, (char*)&ack, sizeof(ack), 0);

            cout << "Sending ACK: " << ack << endl;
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
g++ sharkstopwait.cpp -o sharkstopwait.exe -lws2_32

RUN:
.\sharkstopwait.exe

EXECUTION:
1. Open two terminals.
2. Terminal 1: Run program and select 2 (Receiver).
3. Terminal 2: Run program and select 1 (Sender).
4. Enter number of frames.
5. Sender sends frames one by one.
6. Receiver sends ACK for every frame.
7. Sender proceeds after receiving ACK.

WIRESHARK FILTER:
tcp.port == 8080
*/
