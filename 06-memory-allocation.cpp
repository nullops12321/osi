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
Windows terminal (MSYS2 UCRT64)

Open the MSYS2 UCRT64 terminal on 64-bit Windows.
If g++ is missing, install it once in that terminal:
  pacman -S mingw-w64-ucrt-x86_64-gcc
Then go to the folder containing this file (adjust the path):
  cd "/c/Users/YourName/Downloads/Operating Systems Lab"
  g++ -std=c++20 -pthread 06-memory-allocation.cpp -o 06-memory-allocation.exe
  ./06-memory-allocation.exe

Input to enter
None. The program uses these values from the source:
Memory blocks in KB: 100, 500, 200, 300, 600.
Process sizes in KB: 212, 417, 112, 426.

Output to record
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

Viva explanation

The program tries three contiguous allocation strategies with the same
starting block sizes. First Fit takes the first block with enough free
space. Best Fit scans for the smallest suitable block, and Worst Fit scans
for the largest. Each function gets its own copy of the block sizes so one
strategy cannot affect the next.

After placing a process, the program subtracts its size from that block.
Later processes can use the leftover space. The allocation array starts at
-1, which prints as Not Allocated if no single block fits. In this example
only Best Fit places the 426 KB process. The other strategies still have
free memory, but it is spread across smaller blocks.
*/
