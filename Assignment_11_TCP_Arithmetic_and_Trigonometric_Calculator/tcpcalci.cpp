
#include <iostream>
#include <cmath>
#include <cstring>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice;
    cout << "1. Server\n2. Client\nEnter choice: ";
    cin >> choice;

    SOCKET s, c;
    sockaddr_in addr;
    char buffer[100];

    if (choice == 1) {
        s = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(9090);
        addr.sin_addr.s_addr = INADDR_ANY;

        bind(s, (sockaddr*)&addr, sizeof(addr));
        listen(s, 1);

        cout << "Waiting for client...\n";
        c = accept(s, NULL, NULL);
        cout << "Client connected\n";

        while (true) {
            memset(buffer, 0, sizeof(buffer));
            int n = recv(c, buffer, sizeof(buffer)-1, 0);
            if (n <= 0) break;

            double a, b, result;
            char op[20];

            if (sscanf(buffer, "%s %lf %lf", op, &a, &b) < 2)
                strcpy(buffer, "Invalid input");
            else {
                if (!strcmp(op, "ADD")) result = a+b;
                else if (!strcmp(op, "SUB")) result = a-b;
                else if (!strcmp(op, "MUL")) result = a*b;
                else if (!strcmp(op, "DIV")) result = (b != 0) ? a/b : 0;
                else if (!strcmp(op, "MOD")) result = (b != 0) ? fmod(a,b) : 0;
                else if (!strcmp(op, "POW")) result = pow(a,b);
                else if (!strcmp(op, "SQRT")) result = sqrt(a);
                else if (!strcmp(op, "LOG")) result = log10(a);
                else if (!strcmp(op, "LN")) result = log(a);
                else if (!strcmp(op, "EXP")) result = exp(a);
                else if (!strcmp(op, "SIN")) result = sin(a*3.14159/180);
                else if (!strcmp(op, "COS")) result = cos(a*3.14159/180);
                else if (!strcmp(op, "TAN")) result = tan(a*3.14159/180);
                else if (!strcmp(op, "ASIN")) result = asin(a)*180/3.14159;
                else if (!strcmp(op, "ACOS")) result = acos(a)*180/3.14159;
                else if (!strcmp(op, "ATAN")) result = atan(a)*180/3.14159;
                else {
                    strcpy(buffer, "Unknown operation");
                    send(c, buffer, strlen(buffer), 0);
                    continue;
                }

                sprintf(buffer, "Result = %.6f", result);
            }

            send(c, buffer, strlen(buffer), 0);
        }

        closesocket(c);
        closesocket(s);
    }
    else {
        s = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(9090);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        connect(s, (sockaddr*)&addr, sizeof(addr));

        cout << "Connected to server\n";
        cout << "Enter operation (ADD 10 5, SIN 30):\n";
        cout << "Type QUIT to exit\n";

        string input;
        cin.ignore();

        while (true) {
            cout << "Enter: ";
            getline(cin, input);

            if (input == "QUIT") break;

            send(s, input.c_str(), input.length(), 0);

            memset(buffer, 0, sizeof(buffer));
            recv(s, buffer, sizeof(buffer)-1, 0);

            cout << buffer << endl;
        }

        closesocket(s);
    }

    WSACleanup();
    return 0;
}
/*
=========================================================
TCP CLIENT-SERVER CALCULATOR (Winsock)

Compilation:
g++ tcpcalci.cpp -o tcpcalci -lws2_32

Running the Program:

Step 1:
Open Terminal 1 and run:
.\tcpcalci

Choose:
1. Server

Output:
Waiting for client...

Step 2:
Open Terminal 2 and run:
.\tcpcalci

Choose:
2. Client

Output:
Connected to server

Step 3:
Enter operations from the client side:

ADD 10 5
SUB 20 5
MUL 4 6
DIV 20 5
MOD 10 3
POW 2 8
SQRT 25
LOG 100
LN 2.71828
EXP 2
SIN 30
COS 60
TAN 45
ASIN 0.5
ACOS 0.5
ATAN 1

*/