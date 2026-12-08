
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Hostname to IP address
void forwardLookup(string host) {
    cout << "\nForward DNS Lookup: " << host << endl;

    hostent *entry = gethostbyname(host.c_str());

    if(entry == NULL) {
        cout << "Hostname not found!" << endl;
        return;
    }

    for(int i = 0; entry->h_addr_list[i] != NULL; i++) {
        in_addr address;
        memcpy(&address, entry->h_addr_list[i], sizeof(address));

        cout << "IP Address: " << inet_ntoa(address) << endl;
    }
}

// IP address to hostname
void reverseLookup(string ip) {
    unsigned long address = inet_addr(ip.c_str());

    if(address == INADDR_NONE) {
        cout << "Invalid IPv4 address!" << endl;
        return;
    }

    cout << "\nReverse DNS Lookup: " << ip << endl;

    hostent *entry = gethostbyaddr(
        (char*)&address, sizeof(address), AF_INET
    );

    if(entry != NULL)
        cout << "Hostname: " << entry->h_name << endl;
    else
        cout << "Hostname not found!" << endl;
}

int main() {
    WSADATA wsa;

    if(WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        cout << "Winsock initialization failed!";
        return 1;
    }

    string input;

    cout << "DNS LOOKUP PROGRAM\n";

    while(true) {
        cout << "\nEnter hostname or IP address (exit to quit): ";
        getline(cin, input);

        if(input == "exit" || input.empty())
            break;

        if(inet_addr(input.c_str()) != INADDR_NONE)
            reverseLookup(input);
        else
            forwardLookup(input);
    }

    WSACleanup();
    return 0;
}

/*
COMPILE:
g++ dns.cpp -o dns.exe -lws2_32

RUN:
.\dns.exe

EXAMPLES:
google.com
8.8.8.8
127.0.0.1

WIRESHARK FILTER:
dns
*/
