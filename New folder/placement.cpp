#include <iostream>
using namespace std;

int main() {
    int nb, np;

    cout << "Enter number of blocks: ";
    cin >> nb;
    int block[20];

    cout << "Enter block sizes:\n";
    for(int i=0;i<nb;i++)
        cin >> block[i];

    cout << "Enter number of processes: ";
    cin >> np;
    int process[20];

    cout << "Enter process sizes:\n";
    for(int i=0;i<np;i++)
        cin >> process[i];

    // ---------- FIRST FIT ----------
    cout << "\nFirst Fit:\n";
    for(int i=0;i<np;i++){
        for(int j=0;j<nb;j++){
            if(block[j] >= process[i]){
                cout << "P" << i << " -> Block " << j << endl;
                block[j] -= process[i];
                break;
            }
        }
    }

    // Reset blocks
    cout << "\nBest Fit:\n";
    int block2[20];
    for(int i=0;i<nb;i++) block2[i]=block[i];

    for(int i=0;i<np;i++){
        int best = -1;
        for(int j=0;j<nb;j++){
            if(block2[j] >= process[i]){
                if(best==-1 || block2[j] < block2[best])
                    best = j;
            }
        }
        if(best != -1){
            cout << "P" << i << " -> Block " << best << endl;
            block2[best] -= process[i];
        }
    }

    // ---------- WORST FIT ----------
    cout << "\nWorst Fit:\n";
    int block3[20];
    for(int i=0;i<nb;i++) block3[i]=block[i];

    for(int i=0;i<np;i++){
        int worst = -1;
        for(int j=0;j<nb;j++){
            if(block3[j] >= process[i]){
                if(worst==-1 || block3[j] > block3[worst])
                    worst = j;
            }
        }
        if(worst != -1){
            cout << "P" << i << " -> Block " << worst << endl;
            block3[worst] -= process[i];
        }
    }

    // ---------- NEXT FIT ----------
    cout << "\nNext Fit:\n";
    int block4[20];
    for(int i=0;i<nb;i++) block4[i]=block[i];

    int last = 0;
    for(int i=0;i<np;i++){
        int count = 0;
        while(count < nb){
            if(block4[last] >= process[i]){
                cout << "P" << i << " -> Block " << last << endl;
                block4[last] -= process[i];
                break;
            }
            last = (last + 1) % nb;
            count++;
        }
    }

    return 0;
}












// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Input number of memory blocks nb
// Input size of each block
// Input number of processes np
// Input size of each process
// 🔹 (A) First Fit Algorithm
// For each process:
// Traverse blocks from beginning
// Find first block where block size ≥ process size
// Allocate process to that block
// Reduce block size
// Move to next process
// 🔹 (B) Best Fit Algorithm
// For each process:
// Search all blocks
// Find block with minimum size ≥ process size
// Allocate process
// Reduce block size
// 🔹 (C) Worst Fit Algorithm
// For each process:
// Search all blocks
// Find block with maximum size ≥ process size
// Allocate process
// Reduce block size
// 🔹 (D) Next Fit Algorithm
// Initialize pointer last = 0
// For each process:
// Start searching from last position
// Find first suitable block
// Allocate process
// Update last = position of allocated block
// 🔹 End
// Stop
// 🎯 Viva Summary:
// First Fit → fast, less search ✔️
// Best Fit → less waste but slower ✔️
// Worst Fit → avoids small fragments ✔️
// Next Fit → faster version of First Fit ✔️