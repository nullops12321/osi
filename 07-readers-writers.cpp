#include <iostream>
#include <thread>
#include <semaphore>
#include <mutex>
using namespace std;

binary_semaphore readerCountMutex(1);
binary_semaphore wrt(1);

std::mutex outputMutex;

int readCount = 0;
int sharedData = 0;

void reader(int id) {
    readerCountMutex.acquire();

    readCount++;

    if (readCount == 1) {
        wrt.acquire();
    }

    readerCountMutex.release();

    {
        lock_guard<std::mutex> lock(outputMutex);
        cout << "Reader " << id
             << " reads data: " << sharedData << endl;
    }

    readerCountMutex.acquire();

    readCount--;

    if (readCount == 0) {
        wrt.release();
    }

    readerCountMutex.release();
}

void writer(int id) {
    wrt.acquire();

    sharedData++;

    {
        lock_guard<std::mutex> lock(outputMutex);
        cout << "Writer " << id
             << " writes data: " << sharedData << endl;
    }

    wrt.release();
}

int main() {
    thread r1(reader, 1);
    thread w1(writer, 1);
    thread r2(reader, 2);
    thread r3(reader, 3);
    thread w2(writer, 2);

    r1.join();
    w1.join();
    r2.join();
    r3.join();
    w2.join();

    return 0;
}

/*
g++ -std=c++20 -pthread 07-readers-writers.cpp -o 07-readers-writers.exe
.\07-readers-writers.exe

Sample output
Reader 1 reads data: 0
Reader 2 reads data: 0
Reader 3 reads data: 0
Writer 2 writes data: 1
Writer 1 writes data: 2

Code explanation

main starts three reader threads and two writer threads. A reader updates
readCount while holding readerCountMutex. The first reader acquires wrt and
the last reader releases it. Each writer holds wrt while adding one to
sharedData.

Readers and writers each use outputMutex when printing their ID and the
value they read or wrote. This keeps each output line together. main joins
all five threads before returning. The writer lines report 1 and then 2,
while the values shown by readers depend on when they run.
*/
