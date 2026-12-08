
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// CRC XOR division
string divide(string data, string gen) {
    int n = gen.length();

    for(int i = 0; i <= (int)data.length()-n; i++) {
        if(data[i] == '1') {
            for(int j = 0; j < n; j++) {
                data[i+j] = (data[i+j] == gen[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length()-n+1);
}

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
        string data, gen;

        cout << "Enter dataword: ";
        cin >> data;

        cout << "Enter generator: ";
        cin >> gen;

        if(gen.length() < 2 || gen[0] != '1') {
            cout << "Invalid generator!";
            break;
        }

        string temp = data + string(gen.length()-1, '0');

        string crc = divide(temp, gen);
        string code = data + crc;

        cout << "CRC remainder: " << crc << endl;
        cout << "Generated codeword: " << code << endl;

        // Introduce error
        int pos;
        cout << "Enter error position (0 for no error): ";
        cin >> pos;

        if(pos >= 1 && pos <= (int)code.length())
            code[pos-1] = (code[pos-1] == '0') ? '1' : '0';

        cout << "Sending codeword: " << code << endl;

        s = socket(AF_INET, SOCK_STREAM, 0);

        server.sin_family = AF_INET;
        server.sin_port = htons(8080);
        server.sin_addr.s_addr = inet_addr("127.0.0.1");

        if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
            cout << "Connection failed!" << endl;
            closesocket(s);
            break;
        }

        // Send generator length, generator and codeword
        int g = gen.length();
        int d = code.length();

        send(s, (char*)&g, sizeof(g), 0);
        send(s, gen.c_str(), g, 0);
        send(s, (char*)&d, sizeof(d), 0);
        send(s, code.c_str(), d, 0);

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

        cout << "Waiting for sender..." << endl;

        client = accept(s, NULL, NULL);

        if(client == INVALID_SOCKET) {
            cout << "Connection failed!" << endl;
            closesocket(s);
            break;
        }

        int g, d;
        recv(client, (char*)&g, sizeof(g), 0);

        if(g < 2 || g > 100) {
            cout << "Invalid generator length!";
            closesocket(client);
            closesocket(s);
            break;
        }

        char genBuffer[101] = {};
        recv(client, genBuffer, g, 0);
        string gen(genBuffer, g);

        recv(client, (char*)&d, sizeof(d), 0);

        if(d < (int)gen.length() || d > 1000) {
            cout << "Invalid codeword length!";
            closesocket(client);
            closesocket(s);
            break;
        }

        char codeBuffer[1001] = {};
        recv(client, codeBuffer, d, 0);
        string code(codeBuffer, d);

        cout << "\nReceived codeword: " << code << endl;
        cout << "Generator: " << gen << endl;

        // Check CRC
        string remainder = divide(code, gen);

        cout << "Receiver remainder: " << remainder << endl;

        bool error = false;

        for(char c : remainder) {
            if(c == '1')
                error = true;
        }

        if(error)
            cout << "Error detected!" << endl;
        else
            cout << "No error detected!" << endl;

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
g++ sharkcrc.cpp -o sharkcrc.exe -lws2_32

RUN:
.\sharkcrc.exe

EXECUTION:
1. Open two terminals.
2. Terminal 1: Run program and select 2 (Receiver).
3. Terminal 2: Run program and select 1 (Sender).
4. Enter dataword and generator.
5. Enter error position (0 for no error).
6. Receiver checks the CRC remainder.

WIRESHARK FILTER:
tcp.port == 8080
*/
