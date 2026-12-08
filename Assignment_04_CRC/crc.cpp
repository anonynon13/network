
#include <iostream>
#include <string>
using namespace std;

// Perform XOR division
string divide(string data, string gen) {
    int n = gen.length();

    for (int i = 0; i <= (int)data.length() - n; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < n; j++) {
                data[i+j] = (data[i+j] == gen[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - n + 1);
}

int main() {
    string data, gen;

    cout << "Enter dataword: ";
    cin >> data;

    cout << "Enter generator: ";
    cin >> gen;

    int r = gen.length() - 1;

    // Append zeros to dataword
    string temp = data + string(r, '0');

    // Calculate CRC remainder
    string crc = divide(temp, gen);

    // Generate codeword
    string code = data + crc;

    cout << "\nCRC remainder: " << crc;
    cout << "\nTransmitted codeword: " << code;

    // Introduce error
    int pos;
    cout << "\nEnter error position (0 for no error): ";
    cin >> pos;

    if (pos >= 1 && pos <= (int)code.length())
        code[pos-1] = (code[pos-1] == '0') ? '1' : '0';

    cout << "\nReceived codeword: " << code;

    // Receiver checks CRC
    string check = divide(code, gen);

    cout << "\nReceiver remainder: " << check;

    bool error = false;
    for (char c : check) {
        if (c == '1')
            error = true;
    }

    if (error)
        cout << "\nError detected!";
    else
        cout << "\nNo error detected!";

    return 0;
}

/*
COMPILE:
g++ crc.cpp -o crc.exe

RUN:
.\crc.exe

EXAMPLE:
Dataword: 1101
Generator: 1011
Error position: 3

Enter 0 for no error.
*/
