#include <iostream>
using namespace std;

int main() {
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[10][10], max[10][10], need[10][10];
    int avail[10], finish[10] = {0}, safeSeq[10];

    cout << "Enter Allocation Matrix:\n";
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            cin >> alloc[i][j];

    cout << "Enter Max Matrix:\n";
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            cin >> max[i][j];

    cout << "Enter Available Resources:\n";
    for(int i=0;i<m;i++)
        cin >> avail[i];

    // Calculate Need
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            need[i][j] = max[i][j] - alloc[i][j];

    int count = 0;

    while(count < n) {
        bool found = false;

        for(int i=0;i<n;i++) {
            if(finish[i] == 0) {
                int j;
                for(j=0;j<m;j++)
                    if(need[i][j] > avail[j])
                        break;

                if(j == m) {
                    for(int k=0;k<m;k++)
                        avail[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = true;
                }
            }
        }

        if(!found) {
            cout << "System is NOT in safe state\n";
            return 0;
        }
    }

    cout << "System is in SAFE state\nSafe Sequence: ";
    for(int i=0;i<n;i++)
        cout << "P" << safeSeq[i] << " ";

    return 0;
}



// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Input:
// Number of processes n
// Number of resource types m
// Input:
// Allocation matrix alloc[n][m]
// Maximum matrix max[n][m]
// Available resources avail[m]
// 🔹 Calculate Need Matrix
// For each process:
// need[i][j] = max[i][j] - alloc[i][j]
// 🔹 Safety Algorithm
// Initialize:
// finish[i] = false for all processes
// safeSeq[] to store safe sequence
// count = 0
// While count < n:
// Find a process i such that:
// finish[i] == false
// need[i][j] ≤ avail[j] for all resources
// If such process is found:

// Add its allocation to available:

// avail[j] = avail[j] + alloc[i][j]
// Mark finish[i] = true
// Add process to safeSeq
// Increment count
// If no such process is found:
// System is NOT in safe state → Stop
// 🔹 Safe State
// If all processes are finished:
// System is in SAFE state
// Display safe sequence
// 🔹 End
// Stop
// 🎯 Viva Summary:
// Need = Max – Allocation ✔️
// Safe state → no deadlock ✔️
// Unsafe state → may lead to deadlock ❗
// Banker’s avoids deadlock before allocation ✔️