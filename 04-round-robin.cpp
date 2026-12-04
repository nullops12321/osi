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
