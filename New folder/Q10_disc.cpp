#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

int main() {
    int n, head, size;

    cout << "Enter number of requests: ";
    cin >> n;

    int req[20];
    cout << "Enter requests:\n";
    for(int i=0;i<n;i++) cin >> req[i];

    cout << "Enter initial head position: ";
    cin >> head;

    cout << "Enter disk size (max cylinder): ";
    cin >> size;

    sort(req, req+n);

    // ---------- SCAN ----------
    cout << "\nSCAN:\n";
    int seek = 0, cur = head;

    // move right
    for(int i=0;i<n;i++) {
        if(req[i] >= head) {
            seek += abs(req[i] - cur);
            cur = req[i];
            cout << cur << " ";
        }
    }

    // go to end
    seek += abs(size - 1 - cur);
    cur = size - 1;

    // move left
    for(int i=n-1;i>=0;i--) {
        if(req[i] < head) {
            seek += abs(req[i] - cur);
            cur = req[i];
            cout << cur << " ";
        }
    }

    cout << "\nTotal Seek Time = " << seek << endl;

    // ---------- C-SCAN ----------
    cout << "\nC-SCAN:\n";
    seek = 0;
    cur = head;

    // move right
    for(int i=0;i<n;i++) {
        if(req[i] >= head) {
            seek += abs(req[i] - cur);
            cur = req[i];
            cout << cur << " ";
        }
    }

    // jump to beginning
    seek += abs(size - 1 - cur);
    seek += (size - 1);   // jump from end to 0
    cur = 0;

    // continue from start
    for(int i=0;i<n;i++) {
        if(req[i] < head) {
            seek += abs(req[i] - cur);
            cur = req[i];
            cout << cur << " ";
        }
    }

    cout << "\nTotal Seek Time = " << seek << endl;

    return 0;
}







// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Input number of requests n
// Input request queue
// Input initial head position head
// Input disk size (maximum cylinder)
// Sort the request queue in ascending order
// 🔹 (A) SCAN (Elevator Algorithm)
// Set seek_time = 0
// Set current = head
// ➤ Move Right Direction:
// For each request ≥ head:

// Calculate distance:

// distance = |request - current|
// Add to seek time
// Update current head
// Display movement
// ➤ Go to End:
// Move head to last cylinder (size - 1)
// Add distance to seek time
// ➤ Move Left Direction:
// For remaining requests (< head) in reverse order:
// Calculate distance
// Add to seek time
// Update current head
// Display movement
// Display total seek time
// 🔹 (B) C-SCAN (Circular SCAN)
// Reset seek_time and current = head
// ➤ Move Right Direction:
// For each request ≥ head:
// Calculate distance
// Add to seek time
// Update current
// Display movement
// ➤ Jump to Beginning:
// Move head to end (size - 1)
// Then jump to 0:
// Add full disk distance
// ➤ Continue from Start:
// For requests < head:
// Process in ascending order
// Calculate distance
// Add to seek time
// Update current
// Display movement
// Display total seek time
// 🔹 End
// Stop
// 🎯 Viva Summary:
// SCAN → moves both directions (like elevator) ✔️
// C-SCAN → moves in one direction only ✔️
// C-SCAN gives uniform waiting time ✔️