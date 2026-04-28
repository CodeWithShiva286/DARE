#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n, head;

    cout << "Enter number of requests: ";
    cin >> n;

    int req[20];
    cout << "Enter disk requests:\n";
    for(int i=0;i<n;i++) cin >> req[i];

    cout << "Enter initial head position: ";
    cin >> head;

    // ---------- FCFS ----------
    cout << "\nFCFS:\n";
    int seek = 0, cur = head;

    for(int i=0;i<n;i++) {
        seek += abs(req[i] - cur);
        cur = req[i];
        cout << cur << " ";
    }

    cout << "\nTotal Seek Time = " << seek << endl;

    // ---------- SSTF ----------
    cout << "\nSSTF:\n";
    int visited[20] = {0};
    seek = 0;
    cur = head;

    for(int i=0;i<n;i++) {
        int idx = -1, min = 1e9;

        for(int j=0;j<n;j++) {
            if(!visited[j]) {
                int dist = abs(req[j] - cur);
                if(dist < min) {
                    min = dist;
                    idx = j;
                }
            }
        }

        visited[idx] = 1;
        seek += abs(req[idx] - cur);
        cur = req[idx];

        cout << cur << " ";
    }

    cout << "\nTotal Seek Time = " << seek << endl;

    return 0;
}








// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Input number of disk requests n
// Input request queue
// Input initial head position head
// 🔹 (A) FCFS – First Come First Serve
// Set seek_time = 0
// Set current = head
// For each request in given order:

// Calculate distance:

// distance = |request - current|
// Add to total seek time
// Update current = request
// Display current head movement
// Display total seek time
// 🔹 (B) SSTF – Shortest Seek Time First
// Initialize:
// seek_time = 0
// current = head
// visited[] = false
// Repeat until all requests are served:
// Find request with:
// Minimum distance from current head
// Not yet visited
// Mark it as visited
// Calculate:
// distance = |request - current|
// Add to seek time
// Update current head
// Display movement
// Display total seek time
// 🔹 End
// Stop
// 🎯 Viva Summary:
// Seek Time → total head movement ✔️
// FCFS → simple but inefficient ❗
// SSTF → faster but may cause starvation ❗