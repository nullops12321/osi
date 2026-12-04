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
Windows terminal (MSYS2 UCRT64)

Open the MSYS2 UCRT64 terminal on 64-bit Windows.
If g++ is missing, install it once in that terminal:
  pacman -S mingw-w64-ucrt-x86_64-gcc
Then go to the folder containing this file (adjust the path):
  cd "/c/Users/YourName/Downloads/Operating Systems Lab"
  g++ -std=c++20 -pthread 08-producer-consumer.cpp -o 08-producer-consumer.exe
  ./08-producer-consumer.exe

Input to enter
None. The program uses these values from the source:
The FIFO buffer holds at most 5 items. One producer inserts the
integers 1 through 10, and one consumer removes all 10 in order.

Output to record - one possible run. Record your own run if the
thread order differs.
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

Viva explanation

The two counting semaphores control access to the bounded FIFO queue.
emptySlots starts at five, and the producer waits on it before pushing.
fullSlots starts at zero, and the consumer waits on it before popping. A
binary semaphore, bufferMutex, protects the queue operation and the
corresponding print.

After a push, the producer signals one full slot. After a pop, the consumer
signals one empty slot. Each thread acquires its slot before locking the
queue, so it waits without blocking the other thread's queue access. The
print lines can interleave in different ways, but consumption stays in FIFO
order and the queue ends empty.
*/
