#include <iostream>
#include <string>
using namespace std;

// turn '+' into '-' and '-' into '+'
char flip(char level) {
    if (level == '+') return '-';
    else return '+';
}

int main() {
    string bits;
    cout << "Enter bits: ";
    cin >> bits;

    // 1. Unipolar NRZ: 1 = +V, 0 = 0 V (only one polarity)
    cout << "Unipolar NRZ: ";
    for (char b : bits) {
        if (b == '1') cout << "+ ";
        else cout << "0 ";
    }

    // 2. Polar NRZ (NRZ-L): 1 = +V, 0 = -V
    cout << "\nPolar NRZ:    ";
    for (char b : bits) {
        if (b == '1') cout << "+ ";
        else cout << "- ";
    }

    // 3. NRZ-I: a 1 flips the level, a 0 keeps the same level
    cout << "\nNRZ-I:        ";
    char level = '-';                  // start low
    for (char b : bits) {
        if (b == '1') level = flip(level);
        cout << level << " ";
    }

    // 4. Bipolar (AMI): 0 = 0 V, each 1 alternates + and -
    cout << "\nBipolar AMI:  ";
    char lastOne = '-';
    for (char b : bits) {
        if (b == '0') cout << "0 ";
        else {
            lastOne = flip(lastOne);
            cout << lastOne << " ";
        }
    }

    // 5. Manchester: every bit is two halves
    //    1 = low then high (-+), 0 = high then low (+-)
    cout << "\nManchester:   ";
    for (char b : bits) {
        if (b == '1') cout << "-+ ";
        else cout << "+- ";
    }

    // 6. Differential Manchester: always a flip in the middle of each bit;
    //    a 0 ALSO flips at the start of the bit, a 1 does not
    cout << "\nDiff Manch:   ";
    level = '+';                       // level at the end of the previous bit
    for (char b : bits) {
        char start = level;
        if (b == '0') start = flip(level);
        char end = flip(start);        // mid-bit flip
        cout << start << end << " ";
        level = end;
    }
    cout << "\n";
}
