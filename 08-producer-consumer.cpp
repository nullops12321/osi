#include <iostream>
#include <thread>
#include <semaphore>
#include <queue>
using namespace std;

const int SIZE = 5;

queue<int> buffer;

counting_semaphore<SIZE> emptySlots(SIZE);
counting_semaphore<SIZE> fullSlots(0);
binary_semaphore bufferMutex(1);

void producer() {
    for (int i = 1; i <= 10; i++) {

        emptySlots.acquire();
        bufferMutex.acquire();

        buffer.push(i);

        cout << "Produced: " << i << endl;

        bufferMutex.release();
        fullSlots.release();
    }
}

void consumer() {
    for (int i = 1; i <= 10; i++) {

        fullSlots.acquire();
        bufferMutex.acquire();

        int item = buffer.front();
        buffer.pop();

        cout << "Consumed: " << item << endl;

        bufferMutex.release();
        emptySlots.release();
    }
}

int main() {
    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    return 0;
}
