#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[n], at[n], bt[n], ct[n], tt[n], wt[n];
    int temp;

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "Enter AT and BT of P" << pid[i] << ": ";
        cin >> at[i] >> bt[i];
    }

    // Sorting by Arrival Time using temp
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (at[i] > at[j]) {
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                temp = pid[i];
                pid[i] = pid[j];
                pid[j] = temp;
            }
        }
    }

    int time = 0;

    for (int i = 0; i < n; i++) {
        if (time < at[i])
            time = at[i];

        ct[i] = time + bt[i];
        tt[i] = ct[i] - at[i];   // Turnaround Time
        wt[i] = tt[i] - bt[i];   // Waiting Time

        time = ct[i];
    }

    cout << "\nP\tAT\tBT\tTT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << tt[i] << "\t"
             << wt[i] << endl;
    }

    return 0;
}









// (A) FCFS – First Come First Serve
// ✅ Algorithm:
// Start
// Input number of processes n
// Input Arrival Time (AT) and Burst Time (BT) for each process
// Assign Process IDs
// Sort processes based on Arrival Time (AT)
// Initialize time = 0
// For each process:
// If time < AT[i], set time = AT[i]
// Compute Completion Time: CT[i] = time + BT[i]
// Compute Turnaround Time: TT[i] = CT[i] - AT[i]
// Compute Waiting Time: WT[i] = TT[i] - BT[i]
// Update time = CT[i]
// Display all results (AT, BT, CT, TT, WT)
// Stop
// 🔹 (B) SJF – Shortest Job First (Non-Preemptive)
// ✅ Algorithm:
// Start
// Input number of processes n
// Input AT and BT for each process
// Initialize:
// completed = 0, time = 0
// visited[i] = 0 for all processes
// While completed < n:
// Find process with:
// Minimum BT
// AT ≤ current time
// Not yet executed
// If no process found → increment time
// Else:
// Execute process
// CT = time + BT
// TT = CT - AT
// WT = TT - BT
// Mark as completed
// Update time = CT
// Display results
// Stop
// 🔹 (C) Priority Scheduling (Non-Preemptive)
// ✅ Algorithm:
// Start
// Input number of processes n
// Input AT, BT, and Priority for each process
// Initialize:
// completed = 0, time = 0
// visited[i] = 0
// While completed < n:
// Find process with:
// Highest priority (lowest number = highest priority)
// AT ≤ current time
// Not executed
// If no process found → increment time
// Else:
// Execute process
// Calculate CT, TT, WT
// Mark completed
// Update time
// Display results
// Stop
// 🔹 (D) Round Robin (RR)
// ✅ Algorithm:
// Start
// Input number of processes n
// Input BT for each process
// Input Time Quantum TQ
// Initialize:
// Remaining Time RT[i] = BT[i]
// time = 0
// While any process is not completed:
// For each process:
// If RT[i] > 0:
// If RT[i] > TQ:
// time += TQ
// RT[i] -= TQ
// Else:
// time += RT[i]
// CT[i] = time
// RT[i] = 0
// Calculate:
// TT = CT - AT
// WT = TT - BT
// Display results
// Stop
// 🎯 Viva Quick Summary:
// FCFS → simple, no starvation
// SJF → shortest job first, optimal but starvation possible
// Priority → based on priority, starvation possible
// Round Robin → time-sharing, fair
