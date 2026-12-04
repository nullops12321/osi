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
