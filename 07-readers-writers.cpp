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
