#include <iostream>
using namespace std;

// One-bit ARQ (Stop-and-Wait): send ONE frame, wait for its ACK, then send the next.
// Sequence numbers are only 0 and 1 (one bit), so seq = frame number % 2.
int main() {
    int n, lostFrame, lostAck;
    cout << "Number of frames: ";            cin >> n;
    cout << "Which frame gets lost (-1 = none): "; cin >> lostFrame;
    cout << "Which ACK gets lost (-1 = none): ";   cin >> lostAck;

    for (int i = 0; i < n; i++) {
        int seq = i % 2;
        cout << "Sent frame " << i << " (seq " << seq << ")\n";

        if (i == lostFrame) {                 // case 1: the frame is lost
            cout << "  Frame lost -> no ACK -> timeout -> resend frame " << i << "\n";
            lostFrame = -1;                   // it only gets lost once
            i--;                              // send the same frame again
            continue;
        }

        if (i == lostAck) {                   // case 2: frame arrives but the ACK is lost
            cout << "  Receiver got it, but ACK lost -> timeout -> resend frame " << i << "\n";
            cout << "  (receiver sees seq " << seq << " again and discards the duplicate)\n";
            lostAck = -1;
            i--;
            continue;
        }

        // normal case: ACK asks for the next sequence number
        cout << "  ACK " << (seq + 1) % 2 << " received\n";
    }
    cout << "All frames sent\n";
}
