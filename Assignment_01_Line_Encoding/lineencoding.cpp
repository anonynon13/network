
#include <iostream>
#include <string>
using namespace std;

// Unipolar NRZ
void unipolar(string b) {
    cout << "\nUnipolar NRZ: ";
    for(char c : b)
        cout << (c == '1' ? "+V +V  " : "0 0  ");
    cout << endl;
}

// Polar NRZ
void polar(string b) {
    cout << "Polar NRZ: ";
    for(char c : b)
        cout << (c == '1' ? "+V +V  " : "-V -V  ");
    cout << endl;
}

// NRZ Inverted
void nrzi(string b) {
    int level = -1;
    cout << "NRZ-I: ";

    for(char c : b) {
        if(c == '1') level = -level;

        cout << (level == 1 ? "+V +V  " : "-V -V  ");
    }
    cout << endl;
}

// Bipolar AMI
void ami(string b) {
    int level = -1;
    cout << "Bipolar AMI: ";

    for(char c : b) {
        if(c == '1') {
            level = -level;
            cout << (level == 1 ? "+V +V  " : "-V -V  ");
        }
        else
            cout << "0 0  ";
    }
    cout << endl;
}

// Manchester
void manchester(string b) {
    cout << "Manchester: ";

    for(char c : b) {
        if(c == '0') cout << "+V -V  ";
        else         cout << "-V +V  ";
    }
    cout << endl;
}

// Differential Manchester
void differential(string b) {
    int level = -1;
    cout << "Differential Manchester: ";

    for(char c : b) {
        if(c == '0') level = -level;

        cout << (level == 1 ? "+V " : "-V ");

        level = -level;

        cout << (level == 1 ? "+V  " : "-V  ");
    }
    cout << endl;
}

int main() {
    string bits;

    cout << "LINE ENCODING SCHEMES\n";
    cout << "Enter binary data: ";
    cin >> bits;

    for(char c : bits) {
        if(c != '0' && c != '1') {
            cout << "Invalid binary input!";
            return 1;
        }
    }

    cout << "\nInput: " << bits << endl;
    cout << "\nEncoded Outputs:\n";

    unipolar(bits);
    polar(bits);
    nrzi(bits);
    ami(bits);
    manchester(bits);
    differential(bits);

    return 0;
}

/*
COMPILE:
g++ lineencoding.cpp -o lineencoding.exe

RUN:
.\lineencoding.exe
*/
