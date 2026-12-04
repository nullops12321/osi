#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 4;
    int p[] = {1, 2, 3, 4};
    int bt[] = {5, 3, 8, 6};
    int priority[] = {2, 1, 4, 3};

    int wt[4], tat[4];
    float avgWT = 0, avgTAT = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (priority[i] > priority[j]) {
                swap(priority[i], priority[j]);
                swap(bt[i], bt[j]);
                swap(p[i], p[j]);
            }
        }
    }

    wt[0] = 0;

    for (int i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    cout << "Process\tPriority\tBT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];

        cout << "P" << p[i] << "\t"
             << priority[i] << "\t\t"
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
  g++ -std=c++20 -pthread 03-priority-scheduling.cpp -o 03-priority-scheduling.exe
  ./03-priority-scheduling.exe

Input to enter
None. The program uses these values from the source:
Burst times for P1-P4: 5, 3, 8, 6. Priorities: 2, 1, 4, 3.
All four arrive at time zero. A smaller number means higher priority.

Output to record
Process Priority        BT      WT      TAT
P2      1               3       0       3
P1      2               5       3       8
P4      3               6       8       14
P3      4               8       14      22

Average Waiting Time: 6.25
Average Turnaround Time: 11.75

Viva explanation

The program implements non-preemptive priority scheduling. The nested loops
put smaller priority numbers first and swap the process ID and burst time
with each priority. The order for this input is P2, P1, P4, P3. Each
selected process runs to completion.

The waiting time is the total time spent on earlier processes, and
turnaround is waiting plus burst. The averages come from summing the per-
process values and dividing by four. In a viva, explain that a stream of
high-priority arrivals can starve low-priority jobs. Aging counters this by
raising the effective priority of jobs that have waited.
*/
