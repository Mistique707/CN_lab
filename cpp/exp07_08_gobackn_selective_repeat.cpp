#include <iostream>
using namespace std;

int main() {
    int n, w, lost;
    cout << "Number of frames: ";   cin >> n;
    cout << "Window size: ";        cin >> w;
    cout << "Which frame gets lost: "; cin >> lost;

    // ---------- GO-BACK-N ----------
    cout << "\n--- Go-Back-N ---\n";
    int base = 0;                 // first frame in the current window
    bool alreadyLost = false;     // the frame is lost only the first time
    while (base < n) {
        // send every frame in the window
        for (int i = base; i < base + w && i < n; i++)
            cout << "Sent frame " << i << "\n";

        if (!alreadyLost && lost >= base && lost < base + w) {
            cout << "Frame " << lost << " LOST. Receiver throws away the frames after it.\n";
            cout << "Timeout -> go back and resend from frame " << lost << "\n";
            alreadyLost = true;
            base = lost;          // go back to the lost frame
        } else {
            cout << "ACK received, window slides\n";
            base = base + w;
        }
    }

    // ---------- SELECTIVE REPEAT ----------
    cout << "\n--- Selective Repeat ---\n";
    for (int base = 0; base < n; base = base + w) {
        for (int i = base; i < base + w && i < n; i++) {
            if (i == lost) cout << "Sent frame " << i << " -> LOST\n";
            else cout << "Sent frame " << i << " -> ACK " << i << "\n";
        }
        if (lost >= base && lost < base + w) {     // lost frame was in this window
            cout << "Timeout -> resend ONLY frame " << lost << "\n";
            cout << "Sent frame " << lost << " -> ACK " << lost << "\n";
        }
    }
}
