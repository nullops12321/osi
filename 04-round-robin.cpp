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
g++ -std=c++20 -pthread 04-round-robin.cpp -o 04-round-robin.exe
.\04-round-robin.exe

Output
Time Quantum: 2
Process BT      WT      TAT
P1      5       12      17
P2      4       8       12
P3      8       15      23
P4      6       15      21

Average Waiting Time: 12.5
Average Turnaround Time: 18.25

Code explanation

main copies the four burst times from bt into remaining and sets quantum to
2. The outer loop keeps making passes through the process array. A process
with more than two units left loses two units from remaining and adds two to
the simulated clock.

If a process can finish on its current turn, the code adds only its
remaining time to the clock, sets its waiting time to time minus its
original burst, and clears its remaining time. The passes stop when all
entries are zero. The final loop prints each process's times and the
averages.
*/
