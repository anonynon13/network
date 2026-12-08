#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Becomes false when either side leaves the chat
volatile bool connected = true;

// Runs in a second thread: prints every message the sender sends
DWORD WINAPI receivemsgs(LPVOID p){
    SOCKET sock = (SOCKET)p;
    char buffer[1024];
    int msg;

    while((msg = recv(sock, buffer, sizeof(buffer), 0)) > 0){
        cout << "\n\nClient: " << string(buffer,msg) << "\nYou: ";
        cout.flush();
    }

    // recv stopped while we were still chatting, so the sender has left
    if(connected){
        connected = false;
        cout << "\n\nClient has left the chat. Press Enter to exit.";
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

    // Create a TCP socket and bind it to 127.0.0.1:5000
    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(server, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR){
        cout << "\nBinding failed.";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Wait for the sender to connect
    listen(server, 1);
    cout << "\nWaiting for client on TCP port 5000...";
    cout.flush();

    SOCKET client = accept(server, NULL, NULL);
    if(client == INVALID_SOCKET){
        cout << "\nAccept failed.";
        closesocket(server);
        WSACleanup();
        return 1;
    }
    cout << "\nConnected to client! Type \"/exit\" to quit chat.\n";

    // Receive in a second thread so we can type and receive at the same time
    HANDLE t = CreateThread(NULL, 0, receivemsgs, (LPVOID)client, 0, NULL);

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

        if(send(client, message.c_str(), message.length(), 0) == SOCKET_ERROR){
            cout << "\n\nSending failed.";
            break;
        }
    }

    // Closing the socket also stops the receiving thread
    connected = false;
    shutdown(client, SD_BOTH);
    closesocket(client);
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);

    closesocket(server);
    WSACleanup();

    return 0;
}

/*
COMPILE:
g++ receiver.cpp -o receiver.exe -lws2_32

RUN (start this first, before the sender):
.\receiver.exe

THEN, IN A SECOND TERMINAL:
g++ sender.cpp -o sender.exe -lws2_32
.\sender.exe

USAGE:
Type a message and press Enter to send it.
/exit   -> leave the chat

WIRESHARK FILTER (capture on "Adapter for loopback traffic capture"):
tcp.port == 5000
*/
