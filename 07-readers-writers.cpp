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
Windows terminal (MSYS2 UCRT64)

Open the MSYS2 UCRT64 terminal on 64-bit Windows.
If g++ is missing, install it once in that terminal:
  pacman -S mingw-w64-ucrt-x86_64-gcc
Then go to the folder containing this file (adjust the path):
  cd "/c/Users/YourName/Downloads/Operating Systems Lab"
  g++ -std=c++20 -pthread 07-readers-writers.cpp -o 07-readers-writers.exe
  ./07-readers-writers.exe

Input to enter
None. The program uses these values from the source:
There are three reader threads and two writer threads. The shared
value starts at 0, and each writer adds 1.

Output to record - one possible run. Record your own run if the
thread order differs.
Reader 1 reads data: 0
Reader 2 reads data: 0
Reader 3 reads data: 0
Writer 2 writes data: 1
Writer 1 writes data: 2

Viva explanation

The readers share a counter protected by readerCountMutex. The first reader
acquires wrt on behalf of the group, and the last reader releases it. Each
writer holds wrt while updating the shared value, so its update is exclusive
of both readers and other writers. A separate outputMutex keeps each printed
line intact.

main starts and joins five threads. Scheduling can change which reader sees
which value and which writer runs first. The printed write values are always
1 and then 2. This is a reader-preference solution: if readers keep
arriving, they can keep wrt occupied and postpone a waiting writer.
*/
