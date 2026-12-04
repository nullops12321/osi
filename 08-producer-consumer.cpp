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

/*
g++ -std=c++20 -pthread 08-producer-consumer.cpp -o 08-producer-consumer.exe
.\08-producer-consumer.exe

Sample output
Produced: 1
Produced: 2
Produced: 3
Consumed: 1
Consumed: 2
Consumed: 3
Produced: 4
Produced: 5
Produced: 6
Produced: 7
Produced: 8
Consumed: 4
Consumed: 5
Consumed: 6
Consumed: 7
Consumed: 8
Produced: 9
Produced: 10
Consumed: 9
Consumed: 10

Code explanation

main starts one producer and one consumer. The producer waits for an empty
slot and locks bufferMutex, pushes the next number from 1 to 10, and prints
it. It then releases the mutex and signals fullSlots.

The consumer waits on fullSlots, locks bufferMutex, takes the front item
from the queue, and prints it. It releases the mutex and signals emptySlots
so the producer can reuse the slot. Both loops run ten times, and main joins
both threads before returning.
*/
