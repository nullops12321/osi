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
g++ -std=c++20 -pthread 02-shortest-job-first.cpp -o 02-shortest-job-first.exe
.\02-shortest-job-first.exe

Output
Process BT      WT      TAT
P4      3       0       3
P1      6       3       9
P3      7       9       16
P2      8       16      24

Average Waiting Time: 7
Average Turnaround Time: 13

Code explanation

main starts with burst times of 6, 8, 7, and 3 in bt. The nested loops
compare each burst with later entries. A swap in bt is accompanied by the
same swap in p, so the process IDs stay paired with their bursts. The sorted
IDs are P4, P1, P3, and P2.

The first sorted process gets a waiting time of zero. Each next waiting time
is the preceding waiting time plus the preceding burst. The output loop
calculates turnaround as waiting plus burst, prints the original process ID
from p, and prints the average waiting and turnaround times.
*/
