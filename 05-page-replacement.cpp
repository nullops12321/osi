#include <iostream>
#include <iterator>
#include <vector>
#include <algorithm>
using namespace std;

void LRU(int pages[], int n, int capacity) {
    vector<int> frames;
    int faults = 0;

    for (int i = 0; i < n; i++) {
        auto it = find(frames.begin(), frames.end(), pages[i]);

        if (it != frames.end()) {
            frames.erase(it);
        } else {
            faults++;

            if (std::ssize(frames) == capacity) {
                frames.erase(frames.begin());
            }
        }

        frames.push_back(pages[i]);
    }

    cout << "LRU Page Faults: " << faults << endl;
    cout << "LRU Page Hits: " << n - faults << endl;
}

void FIFO(int pages[], int n, int capacity) {
    vector<int> frames;
    int faults = 0;

    for (int i = 0; i < n; i++) {
        auto it = find(frames.begin(), frames.end(), pages[i]);

        if (it == frames.end()) {
            faults++;

            if (std::ssize(frames) == capacity) {
                frames.erase(frames.begin());
            }

            frames.push_back(pages[i]);
        }
    }

    cout << "\nFIFO Page Faults: " << faults << endl;
    cout << "FIFO Page Hits: " << n - faults << endl;
}

void Optimal(int pages[], int n, int capacity) {
    vector<int> frames;
    int faults = 0;

    for (int i = 0; i < n; i++) {
        if (find(frames.begin(), frames.end(), pages[i])
            != frames.end()) {
            continue;
        }

        faults++;

        if (std::ssize(frames) < capacity) {
            frames.push_back(pages[i]);
        } else {
            int index = 0;
            int farthest = -1;

            for (int j = 0; j < std::ssize(frames); j++) {
                int k;

                for (k = i + 1; k < n; k++) {
                    if (frames[j] == pages[k])
                        break;
                }

                if (k > farthest) {
                    farthest = k;
                    index = j;
                }
            }

            frames[index] = pages[i];
        }
    }

    cout << "\nOptimal Page Faults: " << faults << endl;
    cout << "Optimal Page Hits: " << n - faults << endl;
}

int main() {
    int pages[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int n = sizeof(pages) / sizeof(pages[0]);
    int capacity = 3;

    LRU(pages, n, capacity);
    FIFO(pages, n, capacity);
    Optimal(pages, n, capacity);

    return 0;
}

/*
Windows terminal (MSYS2 UCRT64)

Open the MSYS2 UCRT64 terminal on 64-bit Windows.
If g++ is missing, install it once in that terminal:
  pacman -S mingw-w64-ucrt-x86_64-gcc
Then go to the folder containing this file (adjust the path):
  cd "/c/Users/YourName/Downloads/Operating Systems Lab"
  g++ -std=c++20 -pthread 05-page-replacement.cpp -o 05-page-replacement.exe
  ./05-page-replacement.exe

Input to enter
None. The program uses these values from the source:
Page references: 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2.
Number of page frames: 3.

Output to record
LRU Page Faults: 9
LRU Page Hits: 4

FIFO Page Faults: 10
FIFO Page Hits: 3

Optimal Page Faults: 7
Optimal Page Hits: 6

Viva explanation

Each policy starts with an empty vector of frames. A reference found in the
vector is a hit. A missing page is a fault. On a fault the program inserts
the page and replaces a resident page if every frame is occupied. The hit
count is the number of references minus the fault count.

LRU moves an accessed page to the back of its vector, so it can evict the
least recently used page from the front. FIFO evicts the earliest loaded
page and leaves the order alone on hits. Optimal looks ahead and evicts the
page needed farthest in the future, or a page never needed again. It serves
as a benchmark because real systems lack the future reference sequence.
*/
