#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Becomes false when either peer leaves the chat
volatile bool running = true;

// Runs in a second thread: prints every message Peer 1 sends
DWORD WINAPI receivemsgs(LPVOID p){
    SOCKET sock = (SOCKET)p;
    char buffer[1024];
    int msg;

    while(running){
        sockaddr_in sender{};
        int sendersize = sizeof(sender);

        // Gives up after 2 seconds if nothing arrives, so the loop can check "running" again
        msg = recvfrom(sock, buffer, sizeof(buffer), 0, (sockaddr*)&sender, &sendersize);

        if(msg > 0){
            string message(buffer, msg);
            if(message == "/exit"){
                cout << "\n\nPeer 1 left the chat. Press Enter to exit.";
                cout.flush();
                running = false;
                break;
            }

            cout << "\nPeer 1: " << message << "\nYou: ";
            cout.flush();
        }
    }
    return 0;
}

int main(){
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2), &wsa) != 0){
        cout << "\nWinsock initialization failed.";
        return 1;
    }

    // Peer 2 listens on UDP port 5001
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5001);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Peer 2 sends to Peer 1 on UDP port 5000
    sockaddr_in peer{};
    peer.sin_family = AF_INET;
    peer.sin_port = htons(5000);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD timeout = 2000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    // Receive in a second thread so we can type and receive at the same time
    HANDLE t = CreateThread(NULL, 0, receivemsgs, (LPVOID)sock, 0, NULL);

    cout << "\nPeer 2 ready! Type \"/exit\" to quit chat.\n";

    string message;
    while(running){
        cout << "You: ";
        if(!getline(cin, message))
            break;

        if(!running) break;
        if(message.empty()) continue;

        sendto(sock, message.c_str(), message.length(), 0, (sockaddr*)&peer, sizeof(peer));

        // "/exit" is also sent to Peer 1, so it knows we left
        if(message == "/exit"){
            cout << "\n\nYou have left the chat.";
            break;
        }
    }

    // Closing the socket also stops the receiving thread
    running = false;
    closesocket(sock);
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);

    WSACleanup();

    return 0;
}

/*
COMPILE:
g++ peer2.cpp -o peer2.exe -lws2_32

RUN:
.\peer2.exe

THEN, IN A SECOND TERMINAL:
g++ peer1.cpp -o peer1.exe -lws2_32
.\peer1.exe

USAGE:
Start both peers (in any order) before sending messages.
Type a message and press Enter to send it.
/exit   -> leave the chat

PORTS:
Peer 2 listens on UDP 5001 and sends to UDP 5000.

WIRESHARK FILTER (capture on "Adapter for loopback traffic capture"):
udp.port == 5000 || udp.port == 5001
*/
