
#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool isPower(int n) {
    return n && !(n & (n - 1));
}

int main() {
    int bits, errorPos;

    cout << "Enter number of data bits (7 or 8): ";
    cin >> bits;

    string data;
    cout << "Enter " << bits << "-bit binary data: ";
    cin >> data;

    if ((bits != 7 && bits != 8) || data.length() != bits) {
        cout << "Invalid input!";
        return 0;
    }

    for (char c : data) {
        if (c != '0' && c != '1') {
            cout << "Enter only binary digits!";
            return 0;
        }
    }

    int p = 0;
    while ((1 << p) < bits + p + 1)
        p++;

    int total = bits + p;
    vector<int> code(total + 1, 0);

    // Place data bits
    int k = 0;
    for (int i = 1; i <= total; i++) {
        if (!isPower(i))
            code[i] = data[k++] - '0';
    }

    // Calculate parity bits
    for (int i = 0; i < p; i++) {
        int pos = 1 << i;
        int parity = 0;

        for (int j = 1; j <= total; j++) {
            if ((j & pos) && j != pos)
                parity ^= code[j];
        }

        code[pos] = parity;
    }

    cout << "\nGenerated Hamming Code: ";
    for (int i = 1; i <= total; i++)
        cout << code[i];

    // Introduce error
    cout << "\nEnter error position (0 for no error): ";
    cin >> errorPos;

    if (errorPos >= 1 && errorPos <= total)
        code[errorPos] ^= 1;

    cout << "\nReceived Code: ";
    for (int i = 1; i <= total; i++)
        cout << code[i];

    // Calculate syndrome
    int syndrome = 0;

    for (int i = 1; i <= total; i++) {
        if (code[i])
            syndrome ^= i;
    }

    cout << "\nSyndrome: " << syndrome;

    // Correct error
    if (syndrome > 0 && syndrome <= total) {
        cout << "\nError detected at position " << syndrome;
        code[syndrome] ^= 1;
        cout << "\nError corrected!";
    }
    else if (syndrome == 0) {
        cout << "\nNo error detected!";
    }
    else {
        cout << "\nError cannot be corrected!";
    }

    // Extract original data
    string recovered = "";

    for (int i = 1; i <= total; i++) {
        if (!isPower(i))
            recovered += char(code[i] + '0');
    }

    cout << "\nCorrected Code: ";
    for (int i = 1; i <= total; i++)
        cout << code[i];

    cout << "\nRecovered Data: " << recovered << endl;

    return 0;
}

/*
COMPILE:
g++ exp03.cpp -o exp03

RUN:
./exp03

EXAMPLE:
Enter number of data bits: 8
Enter 8-bit binary data: 10101010
Enter error position: 5

For no error, enter 0.
*/
