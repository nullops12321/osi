#include <iostream>
using namespace std;

int main() {
    int n = 4;
    int bt[] = {5, 4, 8, 6};
    int remaining[4];
    int wt[4], tat[4];

    int quantum = 2;
    int time = 0;
    float avgWT = 0, avgTAT = 0;

    for (int i = 0; i < n; i++) {
        remaining[i] = bt[i];
    }

    while (true) {
        bool done = true;

        for (int i = 0; i < n; i++) {
            if (remaining[i] > 0) {
                done = false;

                if (remaining[i] > quantum) {
                    time += quantum;
                    remaining[i] -= quantum;
                } else {
                    time += remaining[i];
                    wt[i] = time - bt[i];
                    remaining[i] = 0;
                }
            }
        }

        if (done)
            break;
    }

    cout << "Time Quantum: " << quantum << endl;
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
  g++ -std=c++20 -pthread 04-round-robin.cpp -o 04-round-robin.exe
  ./04-round-robin.exe

Input to enter
None. The program uses these values from the source:
Burst times for P1-P4: 5, 4, 8, 6. Time quantum: 2 units.
All four arrive at time zero.

Output to record
Time Quantum: 2
Process BT      WT      TAT
P1      5       12      17
P2      4       8       12
P3      8       15      23
P4      6       15      21

Average Waiting Time: 12.5
Average Turnaround Time: 18.25

Viva explanation

Round Robin cycles through P1 to P4 and skips any process with no CPU time
remaining. Each visit gives a process up to two time units. If it has more
work left, the program subtracts the slice from its remaining burst and
gives the next ready process a turn.

When a process finishes, the simulated clock gives its completion time.
Since arrival time is zero, waiting time is completion time minus the
original burst, and turnaround time equals completion time. Explain the
quantum trade-off in a viva: shorter slices give quicker turns and cause
more context switches, while a large slice makes Round Robin behave like
FCFS.
*/
