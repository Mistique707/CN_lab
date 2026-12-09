#include <iostream>
#include <string>
using namespace std;

// Hamming code for one 7-bit ASCII character.
// 7 data bits + 4 parity bits = 11 bits, positions 1..11.
// Parity bits at 1, 2, 4, 8 (powers of 2). Data bits at 3, 5, 6, 7, 9, 10, 11.
int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};

int main() {
    int code[12] = {0};            // code[1] .. code[11]

    // ---------- SENDER ----------
    char ch;
    cout << "Enter a character: ";
    cin >> ch;

    // 1. turn the character into 7 ASCII bits (most significant bit first)
    int ascii = ch;
    cout << "ASCII " << ascii << " = ";
    for (int i = 0; i < 7; i++) {
        int bit = (ascii >> (6 - i)) & 1;      // pick out bit number (6-i)
        code[dataPos[i]] = bit;                // 2. put it in the next data position
        cout << bit;
    }

    // 3. parity bit p = XOR of every position whose number has bit p set
    //    (so each group ends up with an even number of 1s)
    for (int p = 1; p <= 8; p = p * 2) {
        int x = 0;
        for (int i = 1; i <= 11; i++)
            if ((i & p) && i != p) x = x ^ code[i];
        code[p] = x;
    }

    cout << "\nHamming codeword (positions 1-11): ";
    for (int i = 1; i <= 11; i++) cout << code[i];

    // ---------- RECEIVER ----------
    string r;
    cout << "\nEnter received 11 bits: ";
    cin >> r;                                  // r[0] is position 1
    int rec[12];
    for (int i = 1; i <= 11; i++) rec[i] = r[i - 1] - '0';

    // 4. redo every parity check; a failed check adds its position
    int errorPos = 0;
    for (int p = 1; p <= 8; p = p * 2) {
        int x = 0;
        for (int i = 1; i <= 11; i++)
            if (i & p) x = x ^ rec[i];
        if (x == 1) errorPos = errorPos + p;
    }

    if (errorPos == 0) cout << "No error\n";
    else {
        cout << "Error at position " << errorPos << " -> corrected\n";
        rec[errorPos] = 1 - rec[errorPos];     // 5. flip the wrong bit back
    }

    // 6. read the 7 data bits back and turn them into a character
    int value = 0;
    for (int i = 0; i < 7; i++) value = value * 2 + rec[dataPos[i]];
    cout << "Received character: " << (char)value << "\n";
}
