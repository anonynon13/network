
#include <iostream>
#include <winsock2.h>
#include <algorithm>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Send complete integer
void sendInt(SOCKET s, int x) {
    char *p = (char*)&x;
    int sent = 0;

    while(sent < sizeof(int)) {
        int n = send(s, p + sent, sizeof(int) - sent, 0);
        if(n <= 0) return;
        sent += n;
    }
}

// Receive complete integer
bool recvInt(SOCKET s, int &x) {
    char *p = (char*)&x;
    int received = 0;

    while(received < sizeof(int)) {
        int n = recv(s, p + received, sizeof(int) - received, 0);
        if(n <= 0) return false;
        received += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice;

    cout << "\n1. Sender";
    cout << "\n2. Receiver";
    cout << "\nEnter choice: ";
    cin >> choice;

    SOCKET s, client;
    sockaddr_in server;

    switch(choice) {

    // =============== SENDER ===============
    case 1: {
        int total, window;

        cout << "Enter total number of frames: ";
        cin >> total;

        cout << "Enter window size: ";
        cin >> window;

        if(total <= 0 || window <= 0) {
            cout << "Invalid input!";
            break;
        }

        int lost;

        cout << "Enter frame number to retransmit (0 to "
             << total-1 << ", -1 for none): ";
        cin >> lost;

        if(lost < -1 || lost >= total) {
            cout << "Invalid frame number!";
            break;
        }

        s = socket(AF_INET, SOCK_STREAM, 0);

        server.sin_family = AF_INET;
        server.sin_port = htons(8080);
        server.sin_addr.s_addr = inet_addr("127.0.0.1");

        if(connect(s, (sockaddr*)&server, sizeof(server))
           == SOCKET_ERROR) {
            cout << "Connection failed!";
            closesocket(s);
            break;
        }

        sendInt(s, total);
        sendInt(s, window);

        int base = 0;

        while(base < total) {

            int end = min(base + window, total);

            cout << "\nCurrent window: "
                 << base << " to " << end-1 << endl;

            cout << "\nSending frames:\n";

            // Initial transmission
            for(int i = base; i < end; i++) {

                if(i == lost) {
                    cout << "Frame " << i << " lost!" << endl;
                    continue;
                }

                cout << "Sending Frame " << i << endl;
                sendInt(s, i);
            }

            // End of current transmission
            sendInt(s, -1);

            int ack;

            if(!recvInt(s, ack)) {
                cout << "Connection lost!";
                break;
            }

            cout << "\nReceived ACK: " << ack << endl;

            // Retransmission
            if(ack < end-1) {

                cout << "\nGo-Back-N retransmission:\n";

                for(int i = ack+1; i < end; i++) {
                    cout << "Retransmitting Frame "
                         << i << endl;

                    sendInt(s, i);
                }

                sendInt(s, -1);

                if(!recvInt(s, ack)) {
                    cout << "Connection lost!";
                    break;
                }

                cout << "Final ACK: " << ack << endl;

                // Do not simulate the same loss again
                lost = -1;
            }

            base = ack + 1;

            cout << "Window moved to: "
                 << base << endl;
        }

        if(base == total)
            cout << "\nAll frames sent successfully!" << endl;

        closesocket(s);
        break;
    }

    // =============== RECEIVER ===============
    case 2: {
        s = socket(AF_INET, SOCK_STREAM, 0);

        server.sin_family = AF_INET;
        server.sin_port = htons(8080);
        server.sin_addr.s_addr = INADDR_ANY;

        if(bind(s, (sockaddr*)&server, sizeof(server))
           == SOCKET_ERROR) {
            cout << "Bind failed!";
            closesocket(s);
            break;
        }

        listen(s, 1);

        cout << "Waiting for sender..." << endl;

        client = accept(s, NULL, NULL);

        if(client == INVALID_SOCKET) {
            cout << "Connection failed!";
            closesocket(s);
            break;
        }

        int total, window;

        if(!recvInt(client, total) ||
           !recvInt(client, window)) {
            cout << "Failed to receive settings!";
            closesocket(client);
            closesocket(s);
            break;
        }

        int expected = 0;

        while(expected < total) {

            int frame;

            cout << "\nReceiving frames:\n";

            while(true) {

                if(!recvInt(client, frame))
                    break;

                if(frame == -1)
                    break;

                cout << "Received Frame: "
                     << frame << endl;

                if(frame == expected) {
                    cout << "Frame accepted!" << endl;
                    expected++;
                }
                else {
                    cout << "Out of order frame discarded!"
                         << endl;
                }
            }

            // Cumulative acknowledgement
            int ack = expected - 1;

            cout << "Sending ACK: " << ack << endl;
            sendInt(client, ack);
        }

        cout << "\nAll frames received successfully!" << endl;

        closesocket(client);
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
g++ sharkgobackn.cpp -o sharkgobackn.exe -lws2_32

RUN:
.\sharkgobackn.exe

EXECUTION:
1. Open two terminals.
2. Run Receiver first (select 2).
3. Run Sender (select 1).
4. Enter total frames.
5. Enter window size.
6. Enter frame number to simulate loss.
7. Sender automatically retransmits the missing frame
   and all subsequent frames in that window.

Enter -1 if no frame loss is required.

WIRESHARK FILTER:
tcp.port == 8080
*/
