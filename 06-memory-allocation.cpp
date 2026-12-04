#include <iostream>
#include <iterator>
#include <vector>
using namespace std;

void display(vector<int> allocation, vector<int> process) {
    cout << "Process\tSize\tBlock\n";

    for (int i = 0; i < std::ssize(process); i++) {
        cout << i + 1 << "\t" << process[i] << "\t";

        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";

        cout << endl;
    }
}

void FirstFit(vector<int> block, vector<int> process) {
    vector<int> allocation(process.size(), -1);

    for (int i = 0; i < std::ssize(process); i++) {
        for (int j = 0; j < std::ssize(block); j++) {

            if (block[j] >= process[i]) {
                allocation[i] = j;
                block[j] -= process[i];
                break;
            }
        }
    }

    cout << "\nFirst Fit Allocation\n";
    display(allocation, process);
}

void BestFit(vector<int> block, vector<int> process) {
    vector<int> allocation(process.size(), -1);

    for (int i = 0; i < std::ssize(process); i++) {
        int best = -1;

        for (int j = 0; j < std::ssize(block); j++) {
            if (block[j] >= process[i]) {
                if (best == -1 || block[j] < block[best]) {
                    best = j;
                }
            }
        }

        if (best != -1) {
            allocation[i] = best;
            block[best] -= process[i];
        }
    }

    cout << "\nBest Fit Allocation\n";
    display(allocation, process);
}

void WorstFit(vector<int> block, vector<int> process) {
    vector<int> allocation(process.size(), -1);

    for (int i = 0; i < std::ssize(process); i++) {
        int worst = -1;

        for (int j = 0; j < std::ssize(block); j++) {
            if (block[j] >= process[i]) {
                if (worst == -1 || block[j] > block[worst]) {
                    worst = j;
                }
            }
        }

        if (worst != -1) {
            allocation[i] = worst;
            block[worst] -= process[i];
        }
    }

    cout << "\nWorst Fit Allocation\n";
    display(allocation, process);
}

int main() {
    vector<int> block = {100, 500, 200, 300, 600};
    vector<int> process = {212, 417, 112, 426};

    FirstFit(block, process);
    BestFit(block, process);
    WorstFit(block, process);

    return 0;
}
