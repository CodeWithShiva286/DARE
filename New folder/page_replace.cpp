#include <iostream>
using namespace std;

int main() {
    int n, f;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[20];
    cout << "Enter page reference string:\n";
    for(int i=0;i<n;i++) cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    // ---------- FIFO ----------
    cout << "\nFIFO:\n";
    int frame1[10], front = 0, faults = 0;

    for(int i=0;i<f;i++) frame1[i] = -1;

    for(int i=0;i<n;i++) {
        bool found = false;

        for(int j=0;j<f;j++)
            if(frame1[j] == pages[i])
                found = true;

        if(!found) {
            frame1[front] = pages[i];
            front = (front + 1) % f;
            faults++;
        }

        for(int j=0;j<f;j++)
            cout << frame1[j] << " ";
        cout << endl;
    }

    cout << "Page Faults = " << faults << endl;

    // ---------- LRU ----------
    cout << "\nLRU:\n";
    int frame2[10], time[10], count = 0;
    faults = 0;

    for(int i=0;i<f;i++) frame2[i] = -1;

    for(int i=0;i<n;i++) {
        bool found = false;

        for(int j=0;j<f;j++) {
            if(frame2[j] == pages[i]) {
                count++;
                time[j] = count;
                found = true;
            }
        }

        if(!found) {
            int pos = -1;

            for(int j=0;j<f;j++)
                if(frame2[j] == -1) { pos = j; break; }

            if(pos == -1) {
                int min = time[0];
                pos = 0;
                for(int j=1;j<f;j++)
                    if(time[j] < min) {
                        min = time[j];
                        pos = j;
                    }
            }

            frame2[pos] = pages[i];
            count++;
            time[pos] = count;
            faults++;
        }

        for(int j=0;j<f;j++)
            cout << frame2[j] << " ";
        cout << endl;
    }

    cout << "Page Faults = " << faults << endl;

    return 0;
}





















// Problem 8: Page Replacement (FIFO, LRU)
// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Input number of pages n
// Input page reference string
// Input number of frames f
// Initialize all frames as empty (-1)
// 🔹 (A) FIFO – First In First Out
// Initialize pointer front = 0
// Set page_faults = 0
// For each page in reference string:
// Check if page is already in frame
// If present → no fault
// If not present:
// Replace page at front
// Update front = (front + 1) % f
// Increment page_faults
// Display frame status
// Display total page faults
// 🔹 (B) LRU – Least Recently Used
// Initialize:
// time[] array to track usage
// count = 0, page_faults = 0
// For each page:
// If page is already in frame:
// Update its time (time[i] = ++count)
// Else:
// Check for empty frame
// If empty → place page
// Else:
// Find page with minimum time (least recently used)
// Replace it
// Update time
// Increment page_faults
// Display frame status
// Display total page faults
// 🔹 End
// Stop
// 🎯 Viva Summary:
// Page Fault → page not in memory ✔️
// FIFO → simple but can show Belady’s anomaly ❗
// LRU → better performance, needs tracking ✔️