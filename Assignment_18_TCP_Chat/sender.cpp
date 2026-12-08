#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Becomes false when either side leaves the chat
volatile bool connected = true;

// Runs in a second thread: prints every message the receiver sends
DWORD WINAPI receivemsgs(LPVOID p){
    SOCKET sock = (SOCKET)p;
    char buffer[1024];
    int msg;

    while((msg = recv(sock, buffer, sizeof(buffer), 0)) > 0){
        cout << "\n\nServer: " << string(buffer,msg) << "\nYou: ";
        cout.flush();
    }

    // recv stopped while we were still chatting, so the receiver has left
    if(connected){
        connected = false;
        cout << "\n\nServer has left the chat. Press Enter to exit.";
        cout.flush();
    }
    return 0;
}

int main(){
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2), &wsa) != 0){
        cout << "\nWinsock initialization failed.";
        return 1;
    }

    // Create a TCP socket and connect to the receiver at 127.0.0.1:5000
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "\nConnecting to server on TCP port 5000...";
    cout.flush();

    if(connect(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nConnection failed. Start receiver.exe first.";
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    cout << "\nConnected to server! Type \"/exit\" to quit chat.\n";

    // Receive in a second thread so we can type and receive at the same time
    HANDLE t = CreateThread(NULL, 0, receivemsgs, (LPVOID)sock, 0, NULL);

    string message;
    while(connected){
        cout << "You: ";
        if(!getline(cin, message))
            break;

        if(!connected)
            break;

        if(message == "/exit"){
            cout << "\n\nYou have left the chat.";
            break;
        }

        if(message.empty())
            continue;

        if(send(sock, message.c_str(), message.length(), 0) == SOCKET_ERROR){
            cout << "\n\nSending failed.";
            break;
        }
    }

    // Closing the socket also stops the receiving thread
    connected = false;
    shutdown(sock, SD_BOTH);
    closesocket(sock);
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);

    WSACleanup();

    return 0;
}

/*
COMPILE:
g++ sender.cpp -o sender.exe -lws2_32

RUN (receiver.exe must already be running in another terminal):
.\sender.exe

USAGE:
Type a message and press Enter to send it.
/exit   -> leave the chat

WIRESHARK FILTER (capture on "Adapter for loopback traffic capture"):
tcp.port == 5000
*/
