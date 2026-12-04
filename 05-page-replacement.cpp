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
g++ -std=c++20 -pthread 05-page-replacement.cpp -o 05-page-replacement.exe
.\05-page-replacement.exe

Output
LRU Page Faults: 9
LRU Page Hits: 4

FIFO Page Faults: 10
FIFO Page Hits: 3

Optimal Page Faults: 7
Optimal Page Hits: 6

Code explanation

main passes the same 13 page references and a three-frame capacity to LRU,
FIFO, and Optimal. Each function starts with an empty vector and counts a
fault when the requested page is missing. LRU moves a referenced page to the
back, while FIFO leaves hits in place. On a full-vector fault, both evict
from the front.

Optimal searches the later references for each page currently in memory. On
a fault with no room left, it replaces the page whose next use is farthest
away, treating a page with no later use as the farthest. All three functions
print their fault count and subtract it from the number of references to get
their hit count.
*/
