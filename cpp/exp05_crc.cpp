#include <iostream>
#include <string>
using namespace std;

// Modulo-2 division: like long division, but subtract = XOR.
// Returns the remainder (length = divisor length - 1).
string divide(string data, string divisor) {
    int n = divisor.size();
    for (int i = 0; i + n <= (int)data.size(); i++) {
        if (data[i] == '1') {                       // only divide when the leading bit is 1
            for (int j = 0; j < n; j++) {
                if (data[i + j] == divisor[j]) data[i + j] = '0';   // XOR
                else data[i + j] = '1';
            }
        }
    }
    return data.substr(data.size() - (n - 1));      // last n-1 bits
}

int main() {
    string data, divisor;
    cout << "Data: ";      cin >> data;
    cout << "Divisor: ";   cin >> divisor;

    // ---------- SENDER ----------
    // 1. add (divisor length - 1) zeros at the end
    string padded = data + string(divisor.size() - 1, '0');
    // 2. divide; the remainder is the CRC
    string crc = divide(padded, divisor);
    // 3. send data + CRC
    cout << "CRC = " << crc << "\nSent frame = " << data + crc << "\n";

    // ---------- RECEIVER ----------
    string received;
    cout << "Received frame: ";
    cin >> received;
    string rem = divide(received, divisor);
    // remainder all zeros = no error
    if (rem.find('1') == string::npos) cout << "Remainder " << rem << " -> No error\n";
    else cout << "Remainder " << rem << " -> Error detected\n";
}
