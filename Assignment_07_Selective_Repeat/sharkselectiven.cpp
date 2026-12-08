
#include <iostream>
#include <winsock2.h>
#include <vector>
#include <algorithm>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

void sendInt(SOCKET s, int x) {
    send(s, (char*)&x, sizeof(x), 0);
}


int recvInt(SOCKET s) {
    int x;
    char *p = (char*)&x;
    int received = 0;

    while(received < sizeof(int)) {
        int n = recv(s, p + received,
                     sizeof(int) - received, 0);

        if(n <= 0) return -1;

        received += n;
    }

    return x;
}


int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    int ch;
    cout << "1. Sender\n2. Receiver\nChoice: ";
    cin >> ch;

    SOCKET s, c;
    sockaddr_in a{};

    switch(ch) {

    case 1: {
        int n, win, lost;

        cout << "Total frames: ";
        cin >> n;
        cout << "Window size: ";
        cin >> win;
        cout << "Frame to lose (-1 for none): ";
        cin >> lost;

        if(n <= 0 || win <= 0 || lost < -1 || lost >= n) {
            cout << "Invalid input!";
            break;
        }

        s = socket(AF_INET, SOCK_STREAM, 0);

        a.sin_family = AF_INET;
        a.sin_port = htons(8080);
        a.sin_addr.s_addr = inet_addr("127.0.0.1");

        if(connect(s, (sockaddr*)&a, sizeof(a)) == SOCKET_ERROR) {
            cout << "Connection failed!";
            closesocket(s);
            break;
        }

        sendInt(s, n);
        sendInt(s, win);

        vector<bool> acked(n, false);

        for(int base = 0; base < n; ) {
            int end = min(base + win, n);

            cout << "\nWindow: " << base << " to " << end-1 << endl;

            for(int i = base; i < end; i++) {
                if(i == lost) {
                    cout << "Frame " << i << " lost!\n";
                } else {
                    cout << "Sending Frame " << i << endl;
                    sendInt(s, i);
                }
            }

            sendInt(s, -1);

            int ack;
            while((ack = recvInt(s)) != -2) {
                if(ack >= 0 && ack < n) {
                    acked[ack] = true;
                    cout << "ACK received: " << ack << endl;
                }
            }

            for(int i = base; i < end; i++) {
                if(!acked[i]) {
                    cout << "Retransmitting Frame " << i << endl;
                    sendInt(s, i);
                    sendInt(s, -1);

                    ack = recvInt(s);
                    if(ack == i) {
                        acked[i] = true;
                        cout << "ACK received: " << ack << endl;
                    }
                }
            }

            while(base < n && acked[base])
                base++;
        }

        cout << "\nAll frames sent successfully!";
        closesocket(s);
        break;
    }

    case 2: {
        s = socket(AF_INET, SOCK_STREAM, 0);

        a.sin_family = AF_INET;
        a.sin_port = htons(8080);
        a.sin_addr.s_addr = INADDR_ANY;

        if(bind(s, (sockaddr*)&a, sizeof(a)) == SOCKET_ERROR) {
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

        int n = recvInt(c);
        int win = recvInt(c);

        if(n <= 0 || win <= 0) {
            cout << "Invalid settings!";
            closesocket(c);
            closesocket(s);
            break;
        }

        vector<bool> buffer(n, false);
        int next = 0;

        while(next < n) {
            int f;

            while((f = recvInt(c)) != -1) {
                cout << "Received Frame " << f << endl;

                if(f >= 0 && f < n) {
                    if(f == next) {
                        cout << "Frame accepted!\n";
                        next++;

                        while(next < n && buffer[next]) {
                            cout << "Buffered Frame " << next
                                 << " delivered!\n";
                            buffer[next++] = false;
                        }
                    }
                    else if(f > next && !buffer[f]) {
                        buffer[f] = true;
                        cout << "Frame buffered!\n";
                    }

                    sendInt(c, f);
                }
            }

            sendInt(c, -2);
        }

        cout << "\nAll frames received successfully!";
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
g++ sharkselectiven.cpp -o sharkselectiven.exe -lws2_32

RUN:
.\sharkselectiven.exe

Run Receiver first, then Sender.

WIRESHARK FILTER:
tcp.port == 8080
*/
