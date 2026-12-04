#include <iostream>
using namespace std;

int main() {
    int n = 4;
    int bt[] = {5, 3, 8, 6};
    int wt[4], tat[4];
    float avgWT = 0, avgTAT = 0;

    wt[0] = 0;

    for (int i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    cout << "Process\tBT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];

        cout << "P" << i + 1 << "\t"
             << bt[i] << "\t"
             << wt[i] << "\t"
             << tat[i] << endl;
    }

    cout << "\nAverage Waiting Time: " << avgWT / n;
    cout << "\nAverage Turnaround Time: " << avgTAT / n;

    return 0;
}

/*
Windows terminal (MSYS2 UCRT64)

Open the MSYS2 UCRT64 terminal on 64-bit Windows.
If g++ is missing, install it once in that terminal:
  pacman -S mingw-w64-ucrt-x86_64-gcc
Then go to the folder containing this file (adjust the path):
  cd "/c/Users/YourName/Downloads/Operating Systems Lab"
  g++ -std=c++20 -pthread 01-first-come-first-served.cpp -o 01-first-come-first-served.exe
  ./01-first-come-first-served.exe

Input to enter
None. The program uses these values from the source:
Burst times for P1-P4: 5, 3, 8, 6. All four arrive at time zero.

Output to record
Process BT      WT      TAT
P1      5       0       5
P2      3       5       8
P3      8       8       16
P4      6       16      22

Average Waiting Time: 7.25
Average Turnaround Time: 12.75

Viva explanation

FCFS runs processes in arrival order. Since this program assumes they all
arrive at time zero, the order of the burst-time array breaks the tie. It is
non-preemptive, so a process keeps the CPU until its burst finishes.

The first process has a waiting time of zero. Each later waiting time is the
previous process's waiting time plus its burst. The program adds a process's
own burst to its waiting time to get turnaround time, then averages both
columns. In a viva, explain the convoy effect: one long burst can make
several short jobs wait.
*/
