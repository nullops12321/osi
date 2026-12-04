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
g++ -std=c++20 -pthread 03-priority-scheduling.cpp -o 03-priority-scheduling.exe
.\03-priority-scheduling.exe

Output
Process Priority        BT      WT      TAT
P2      1               3       0       3
P1      2               5       3       8
P4      3               6       8       14
P3      4               8       14      22

Average Waiting Time: 6.25
Average Turnaround Time: 11.75

Code explanation

main stores the process IDs, burst times, and priorities in three parallel
arrays. The nested loops put the smallest priority number first by swapping
all three entries together. For the priorities 2, 1, 4, and 3, the sorted
IDs are P2, P1, P4, and P3.

The waiting-time loop adds the bursts of the processes that appear earlier
in the sorted order. The output loop adds each process's own burst to its
waiting time to get turnaround, prints the priority and times, and uses the
two accumulated totals to calculate the averages.
*/
