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
g++ -std=c++20 -pthread 01-first-come-first-served.cpp -o 01-first-come-first-served.exe
.\01-first-come-first-served.exe

Output
Process BT      WT      TAT
P1      5       0       5
P2      3       5       8
P3      8       8       16
P4      6       16      22

Average Waiting Time: 7.25
Average Turnaround Time: 12.75

Code explanation

main sets the four burst times in bt to 5, 3, 8, and 6. It sets wt[0] to
zero, then fills each later waiting time by adding the previous process's
burst to the previous waiting time. The array order determines which process
runs first.

The output loop calculates each turnaround time as waiting time plus burst
time. It prints the process number and the three times, adds the waiting and
turnaround values to their totals, and divides both totals by n to print the
averages.
*/
