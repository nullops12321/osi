#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 4;
    int bt[] = {6, 8, 7, 3};
    int p[] = {1, 2, 3, 4};
    int wt[4], tat[4];
    float avgWT = 0, avgTAT = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bt[i] > bt[j]) {
                swap(bt[i], bt[j]);
                swap(p[i], p[j]);
            }
        }
    }

    wt[0] = 0;

    for (int i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    cout << "Process\tBT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];

        cout << "P" << p[i] << "\t"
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
  g++ -std=c++20 -pthread 02-shortest-job-first.cpp -o 02-shortest-job-first.exe
  ./02-shortest-job-first.exe

Input to enter
None. The program uses these values from the source:
Burst times for P1-P4: 6, 8, 7, 3. All four arrive at time zero.

Output to record
Process BT      WT      TAT
P4      3       0       3
P1      6       3       9
P3      7       9       16
P2      8       16      24

Average Waiting Time: 7
Average Turnaround Time: 13

Viva explanation

This is non-preemptive Shortest Job First. The nested loops sort processes
by burst time and swap each process ID along with its burst. With all four
ready at time zero, the resulting execution order is P4, P1, P3, P2. Once a
process starts, it runs to completion.

Each waiting time is the sum of the earlier bursts in the sorted order.
Turnaround time is waiting time plus the process's own burst. SJF minimizes
average waiting time when all jobs are initially ready and their burst times
are known. With ongoing arrivals, long jobs can starve while shorter ones
keep arriving.
*/
