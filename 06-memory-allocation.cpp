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

/*
g++ -std=c++20 -pthread 06-memory-allocation.cpp -o 06-memory-allocation.exe
.\06-memory-allocation.exe

Output
First Fit Allocation
Process Size    Block
1       212     2
2       417     5
3       112     2
4       426     Not Allocated

Best Fit Allocation
Process Size    Block
1       212     4
2       417     2
3       112     3
4       426     5

Worst Fit Allocation
Process Size    Block
1       212     5
2       417     2
3       112     5
4       426     Not Allocated

Code explanation

main passes a copy of the same five block sizes to each allocation function.
FirstFit stops at the first suitable block. BestFit and WorstFit scan the
block vector and keep the index of the smallest or largest suitable block,
respectively.

When a function finds a block, it stores the index in allocation and
subtracts the process size from that block's available space. A later
process can use the remaining space. display adds one to each stored index
to print the block number and prints Not Allocated for entries still set to
-1.
*/
