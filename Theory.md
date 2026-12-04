# Operating Systems Lab Theory

## Experiment 1 · First Come, First Served (FCFS)

### Theory

First Come, First Served (FCFS) is a non-preemptive CPU scheduling algorithm in which processes are executed in the order of their arrival. Once a process starts execution, it continues until completion.

FCFS uses a FIFO queue for process scheduling. It is simple to implement but may result in higher waiting time when shorter processes wait for longer processes. This is known as the convoy effect.

### Formulas

- **Turnaround Time (TAT)** = Completion Time − Arrival Time
- **Waiting Time (WT)** = Turnaround Time − Burst Time
- **Average WT** = Sum of Waiting Times ÷ Number of Processes
- **Average TAT** = Sum of Turnaround Times ÷ Number of Processes

### Data and Output Table

| Process | AT | BT | CT | WT | TAT |
| --- | ---: | ---: | ---: | ---: | ---: |
| P1 | 0 | 5 | 5 | 0 | 5 |
| P2 | 0 | 3 | 8 | 5 | 8 |
| P3 | 0 | 8 | 16 | 8 | 16 |
| P4 | 0 | 6 | 22 | 16 | 22 |

### Gantt Chart

| Process | Start | End |
| --- | ---: | ---: |
| P1 | 0 | 5 |
| P2 | 5 | 8 |
| P3 | 8 | 16 |
| P4 | 16 | 22 |

Times are in units.

### Calculations

| Measure | Substitution | Result |
| --- | --- | ---: |
| Average WT | (0 + 5 + 8 + 16) ÷ 4 | 7.25 units |
| Average TAT | (5 + 8 + 16 + 22) ÷ 4 | 12.75 units |

## Experiment 2 · Shortest Job First (SJF)

### Theory

Shortest Job First (SJF) is a CPU scheduling algorithm in which the available process having the shortest burst time is executed first. In non-preemptive SJF, a process continues its execution until completion.

SJF minimizes average waiting time when all processes are available initially. However, processes having longer burst times may suffer from starvation if shorter processes continuously arrive.

### Formulas

- **Turnaround Time (TAT)** = Completion Time − Arrival Time
- **Waiting Time (WT)** = Turnaround Time − Burst Time
- **Average WT** = Total Waiting Time ÷ Number of Processes
- **Average TAT** = Total Turnaround Time ÷ Number of Processes

### Data and Output Table

| Process | AT | BT | CT | WT | TAT |
| --- | ---: | ---: | ---: | ---: | ---: |
| P4 | 0 | 3 | 3 | 0 | 3 |
| P1 | 0 | 6 | 9 | 3 | 9 |
| P3 | 0 | 7 | 16 | 9 | 16 |
| P2 | 0 | 8 | 24 | 16 | 24 |

### Gantt Chart

| Process | Start | End |
| --- | ---: | ---: |
| P4 | 0 | 3 |
| P1 | 3 | 9 |
| P3 | 9 | 16 |
| P2 | 16 | 24 |

Times are in units.

### Calculations

| Measure | Substitution | Result |
| --- | --- | ---: |
| Average WT | (0 + 3 + 9 + 16) ÷ 4 | 7 units |
| Average TAT | (3 + 9 + 16 + 24) ÷ 4 | 13 units |

## Experiment 3 · Priority Scheduling

### Theory

Priority Scheduling is a CPU scheduling algorithm in which each process is assigned a priority. The process having the highest priority is executed first. In this experiment, a smaller priority number represents a higher priority.

Priority Scheduling can be preemptive or non-preemptive. Its major disadvantage is starvation of low-priority processes. Aging can overcome starvation by gradually increasing the priority of waiting processes.

### Formulas

- **Turnaround Time (TAT)** = Completion Time − Arrival Time
- **Waiting Time (WT)** = Turnaround Time − Burst Time
- **Average WT** = Total Waiting Time ÷ Number of Processes
- **Average TAT** = Total Turnaround Time ÷ Number of Processes

### Data and Output Table

| Process | Priority | AT | BT | CT | WT | TAT |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| P2 | 1 | 0 | 3 | 3 | 0 | 3 |
| P1 | 2 | 0 | 5 | 8 | 3 | 8 |
| P4 | 3 | 0 | 6 | 14 | 8 | 14 |
| P3 | 4 | 0 | 8 | 22 | 14 | 22 |

### Gantt Chart

| Process | Start | End |
| --- | ---: | ---: |
| P2 | 0 | 3 |
| P1 | 3 | 8 |
| P4 | 8 | 14 |
| P3 | 14 | 22 |

Times are in units.

### Calculations

| Measure | Substitution | Result |
| --- | --- | ---: |
| Average WT | (0 + 3 + 8 + 14) ÷ 4 | 6.25 units |
| Average TAT | (3 + 8 + 14 + 22) ÷ 4 | 11.75 units |

## Experiment 4 · Round Robin (RR) Scheduling

### Theory

Round Robin is a preemptive CPU scheduling algorithm in which each process receives a fixed amount of CPU time called the time quantum. If a process does not complete within its time quantum, it is moved to the end of the ready queue.

Round Robin provides fair CPU allocation and is commonly used in time-sharing operating systems. A very small time quantum increases context switching, while a very large time quantum makes it behave like FCFS.

### Formulas

- **Remaining Burst Time** = Previous Remaining Time − Executed Time
- **Turnaround Time (TAT)** = Completion Time − Arrival Time
- **Waiting Time (WT)** = Turnaround Time − Burst Time
- **Average WT** = Total Waiting Time ÷ Number of Processes
- **Average TAT** = Total Turnaround Time ÷ Number of Processes

- **Time Quantum** = 2 units

### Data and Output Table

| Process | AT | BT | CT | WT | TAT |
| --- | ---: | ---: | ---: | ---: | ---: |
| P1 | 0 | 5 | 17 | 12 | 17 |
| P2 | 0 | 4 | 12 | 8 | 12 |
| P3 | 0 | 8 | 23 | 15 | 23 |
| P4 | 0 | 6 | 21 | 15 | 21 |

### Gantt Chart

| Process | Start | End |
| --- | ---: | ---: |
| P1 | 0 | 2 |
| P2 | 2 | 4 |
| P3 | 4 | 6 |
| P4 | 6 | 8 |
| P1 | 8 | 10 |
| P2 | 10 | 12 |
| P3 | 12 | 14 |
| P4 | 14 | 16 |
| P1 | 16 | 17 |
| P3 | 17 | 19 |
| P4 | 19 | 21 |
| P3 | 21 | 23 |

Times are in units.

### Calculations

| Measure | Substitution | Result |
| --- | --- | ---: |
| Average WT | (12 + 8 + 15 + 15) ÷ 4 | 12.5 units |
| Average TAT | (17 + 12 + 23 + 21) ÷ 4 | 18.25 units |

## Experiment 5 · Page Replacement Policies

### Theory

Page replacement algorithms are used in virtual memory management. When a requested page is not present in physical memory, a page fault occurs. If all frames are occupied, an existing page must be replaced.

The main objective of page replacement algorithms is to minimize page faults and improve memory utilization.

### (A) Least Recently Used (LRU)

LRU replaces the page that has not been accessed for the longest period of time. It uses previous page references to determine which page should be removed.

LRU generally provides good performance because recently used pages are likely to be accessed again. However, maintaining the history of page references adds overhead.

### (B) First In First Out (FIFO)

FIFO replaces the page that was loaded into memory first. It maintains pages in a queue and removes the oldest page whenever a replacement is required.

FIFO is simple to implement but may replace frequently used pages. Increasing the number of frames can sometimes increase page faults, which is called Belady's anomaly.

### (C) Optimal Page Replacement

Optimal Page Replacement replaces the page whose next reference is farthest in the future or which will never be used again.

It produces the minimum possible number of page faults. However, it is generally impractical because the operating system cannot predict future page references accurately.

### Sample Data

**Reference string**

`7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2`

- **Number of Frames** = 3
- **Total Page References** = 13

### Page Reference Table

| Page | LRU | FIFO | Optimal |
| ---: | --- | --- | --- |
| 7 | F | F | F |
| 0 | F | F | F |
| 1 | F | F | F |
| 2 | F | F | F |
| 0 | H | H | H |
| 3 | F | F | F |
| 0 | H | F | H |
| 4 | F | F | F |
| 2 | F | F | H |
| 3 | F | F | H |
| 0 | F | F | F |
| 3 | H | H | H |
| 2 | H | H | H |

- **F** = Page Fault
- **H** = Page Hit

### Formulas

- **Page Hits** = Total Page References − Page Faults

- **Hit Ratio** = (Page Hits ÷ Total Page References) × 100

- **Fault Ratio** = (Page Faults ÷ Total Page References) × 100

### Result Table

| Algorithm | Faults | Hits | Hit Ratio | Fault Ratio |
| --- | ---: | ---: | ---: | ---: |
| LRU | 9 | 4 | 30.77% | 69.23% |
| FIFO | 10 | 3 | 23.08% | 76.92% |
| Optimal | 7 | 6 | 46.15% | 53.85% |

### Calculations

#### LRU

| Measure | Substitution | Result |
| --- | --- | ---: |
| Page Hits | 13 − 9 | 4 |
| Hit Ratio | (4 ÷ 13) × 100 | 30.77% |
| Fault Ratio | (9 ÷ 13) × 100 | 69.23% |

#### FIFO

| Measure | Substitution | Result |
| --- | --- | ---: |
| Page Hits | 13 − 10 | 3 |
| Hit Ratio | (3 ÷ 13) × 100 | 23.08% |
| Fault Ratio | (10 ÷ 13) × 100 | 76.92% |

#### Optimal

| Measure | Substitution | Result |
| --- | --- | ---: |
| Page Hits | 13 − 7 | 6 |
| Hit Ratio | (6 ÷ 13) × 100 | 46.15% |
| Fault Ratio | (7 ÷ 13) × 100 | 53.85% |

## Experiment 6 · Memory Management Algorithms

### Theory

Memory management is a function of the operating system responsible for allocating and deallocating memory to different processes. It ensures efficient utilization of available memory.

First Fit, Best Fit and Worst Fit are contiguous memory allocation algorithms that differ in the way they select available memory blocks.

### (A) First Fit

First Fit allocates the first available memory block that is large enough to accommodate the process. Searching starts from the beginning of the available memory blocks.

It is generally fast because searching stops as soon as a suitable block is found. However, it may result in external fragmentation.

### (B) Best Fit

Best Fit allocates the smallest available memory block that is large enough to accommodate the process. It searches all available blocks before making an allocation.

Best Fit minimizes the remaining space in the selected block but may create small unusable memory fragments.

### (C) Worst Fit

Worst Fit allocates the largest available memory block to a process. It searches all available memory blocks before selecting the largest suitable block.

Its objective is to leave a sufficiently large remaining block for future processes. However, it may consume large memory blocks unnecessarily.

### Sample Memory Blocks

| Block | Size (KB) |
| --- | ---: |
| B1 | 100 |
| B2 | 500 |
| B3 | 200 |
| B4 | 300 |
| B5 | 600 |
| Total | 1700 |

### Process Allocation Table

| Process | Size(KB) | First Fit | Best Fit | Worst Fit |
| --- | ---: | --- | --- | --- |
| P1 | 212 | B2 | B4 | B5 |
| P2 | 417 | B5 | B2 | B2 |
| P3 | 112 | B2 | B3 | B5 |
| P4 | 426 | NA | B5 | NA |

- **NA** = Not Allocated

### Formulas

- **Remaining Block Size** = Block Size − Process Size

- **Total Free Memory** = Total Memory − Allocated Memory

- **Memory Utilization** = (Allocated Memory ÷ Total Memory) × 100

### Result Table

| Parameter | First Fit | Best Fit | Worst Fit |
| --- | ---: | ---: | ---: |
| Allocated Processes | 3 | 4 | 3 |
| Unallocated Processes | 1 | 0 | 1 |
| Allocated Memory (KB) | 741 | 1167 | 741 |
| Free Memory (KB) | 959 | 533 | 959 |
| Memory Utilization | 43.59% | 68.65% | 43.59% |

### Calculations

#### First Fit

| Measure | Substitution | Result |
| --- | --- | ---: |
| Allocated Memory | 212 + 417 + 112 | 741 KB |
| Free Memory | 1700 − 741 | 959 KB |
| Memory Utilization | (741 ÷ 1700) × 100 | 43.59% |

#### Best Fit

| Measure | Substitution | Result |
| --- | --- | ---: |
| Allocated Memory | 212 + 417 + 112 + 426 | 1167 KB |
| Free Memory | 1700 − 1167 | 533 KB |
| Memory Utilization | (1167 ÷ 1700) × 100 | 68.65% |

#### Worst Fit

| Measure | Substitution | Result |
| --- | --- | ---: |
| Allocated Memory | 212 + 417 + 112 | 741 KB |
| Free Memory | 1700 − 741 | 959 KB |
| Memory Utilization | (741 ÷ 1700) × 100 | 43.59% |

## Experiment 7 · Reader-Writer Problem Using Semaphores

### Theory

The Reader-Writer problem is a classical process synchronization problem in which multiple processes access a common shared resource. Multiple readers can read the shared data simultaneously, but only one writer can modify the data at a time.

Semaphores are used to prevent race conditions and maintain data consistency. A writer cannot access the shared resource while any reader or another writer is accessing it. Mutual exclusion ensures safe access to shared data.

### Initial Data

| Parameter | Initial Value |
| --- | ---: |
| Number of Readers | 3 |
| Number of Writers | 2 |
| Reader Count Semaphore | 1 |
| Write Semaphore (wrt) | 1 |
| Read Count | 0 |
| Shared Data | 0 |

### Semaphore Operations

- `wait(S)` Acquires the semaphore and waits if unavailable.

- `signal(S)` Releases the semaphore.

- `readCount++` Increases the number of active readers.

- `readCount--` Decreases the number of active readers.

### Synchronization Conditions

1. When readCount becomes 1, the first reader acquires the write semaphore.

2. When readCount becomes 0, the last reader releases the write semaphore.

3. A writer must acquire the write semaphore before modifying shared data.

4. Multiple readers can access shared data simultaneously.

5. Only one writer can access shared data at a time.

### Possible Output Table

| Operation | Shared Data |
| --- | ---: |
| Reader 1 reads | 0 |
| Writer 1 writes | 1 |
| Reader 2 reads | 1 |
| Reader 3 reads | 1 |
| Writer 2 writes | 2 |

- **Final Shared Data** = 2

Note: The order of operations may vary because threads execute concurrently. Reader preference may also cause writer starvation.

## Experiment 8 · Producer-Consumer Using Semaphores

### Theory

The Producer-Consumer problem is a classical process synchronization problem in which a producer generates data and inserts it into a shared buffer, while a consumer removes data from the buffer.

Semaphores ensure that the producer does not insert data into a full buffer and the consumer does not remove data from an empty buffer. Mutual exclusion ensures that only one thread modifies the buffer at a time, preventing race conditions.

### Initial Data

| Parameter | Initial Value |
| --- | ---: |
| Buffer Size | 5 |
| Number of Items | 10 |
| Empty Semaphore | 5 |
| Full Semaphore | 0 |
| Mutex Semaphore | 1 |

### Semaphore Operations

#### Producer

1. `wait(empty)`
2. `wait(mutex)`
3. `Insert item into buffer`
4. `signal(mutex)`
5. `signal(full)`

#### Consumer

1. `wait(full)`
2. `wait(mutex)`
3. `Remove item from buffer`
4. `signal(mutex)`
5. `signal(empty)`

### Formulas

- **Occupied Slots** = Produced Items − Consumed Items

- **Empty Slots** = Buffer Size − Occupied Slots

- **Empty Slots + Occupied Slots** = Buffer Size

### Sample Execution Table (First Four Items)

| Operation | Item | Occupied Slots | Empty Slots |
| --- | ---: | ---: | ---: |
| Initial State | - | 0 | 5 |
| Produce | 1 | 1 | 4 |
| Produce | 2 | 2 | 3 |
| Produce | 3 | 3 | 2 |
| Consume | 1 | 2 | 3 |
| Consume | 2 | 1 | 4 |
| Produce | 4 | 2 | 3 |
| Consume | 3 | 1 | 4 |
| Consume | 4 | 0 | 5 |

### Final Result

- **Total Items Produced** = 10
- **Total Items Consumed** = 10

- **Occupied Slots** = 10 − 10 = 0

- **Empty Slots** = 5 − 0 = 5

The buffer becomes empty after all ten items are produced and consumed. The actual execution order may vary due to concurrent thread execution.

## Formula Reference and Abbreviations

### Abbreviations

| Abbreviation | Meaning |
| --- | --- |
| AT | Arrival Time |
| BT | Burst Time |
| CT | Completion Time |
| WT | Waiting Time |
| TAT | Turnaround Time |
| RT | Response Time |
| AWT | Average Waiting Time |
| ATAT | Average Turnaround Time |
| n | Number of Processes |

### Formulas

- **Turnaround Time** = Completion Time − Arrival Time

- **Waiting Time** = Turnaround Time − Burst Time

- **Response Time** = First Execution Time − Arrival Time

- **Average Waiting Time** = Sum of Waiting Times ÷ n

- **Average Turnaround Time** = Sum of Turnaround Times ÷ n

- **Throughput** = Number of Completed Processes ÷ Total Time

- **CPU Utilization** = (CPU Busy Time ÷ Total Time) × 100

- **Page Hits** = Total Page References − Page Faults

- **Page Hit Ratio** = (Page Hits ÷ Total References) × 100

- **Page Fault Ratio** = (Page Faults ÷ Total References) × 100

- **Remaining Memory** = Block Size − Process Size

- **Memory Utilization** = (Allocated Memory ÷ Total Memory) × 100

- **Occupied Buffer Slots** = Produced Items − Consumed Items

- **Empty Buffer Slots** = Buffer Size − Occupied Slots

## Summary of CPU Scheduling Results

| Algorithm | Average WT | Average TAT |
| --- | ---: | ---: |
| FCFS | 7.25 | 12.75 |
| SJF | 7.00 | 13.00 |
| Priority | 6.25 | 11.75 |
| Round Robin | 12.50 | 18.25 |

### Note

1. All processes are assumed to arrive at time zero.
2. SJF and Priority Scheduling are non-preemptive.
3. Round Robin uses a time quantum of 2 units.
4. All sample data corresponds to the C++ programs.
5. Waiting and turnaround times apply to Experiments 1-4.
6. Remaining space in each block can be reused in Experiment 6.
7. Output order may vary in Experiments 7 and 8.
8. Scheduling averages use different sample workloads and should not be treated as a direct comparison of algorithm performance.

## Trade-offs at a Glance

| Approach | Strength | Limitation |
| --- | --- | --- |
| FCFS | Simple FIFO queue with little scheduling overhead. | A long job can delay many short jobs (convoy effect). |
| Non-preemptive SJF | Minimizes average waiting time when all jobs are ready and burst lengths are known. | Burst lengths need to be estimated in practice. Long jobs can starve as short jobs arrive. |
| Priority scheduling | Runs higher-priority jobs first. | Low-priority jobs can starve. Aging can reduce this risk. |
| Round Robin | Gives each ready job a regular turn. | A short quantum adds context switches. A long quantum approaches FCFS. |
| LRU | Favors recently used pages and works well with temporal locality. | Exact LRU requires tracking the order of page accesses. |
| FIFO replacement | Tracks only the order in which pages entered memory. | Can evict heavily used pages. More frames can sometimes increase faults. |
| Optimal replacement | Gives the minimum possible fault count for a known reference sequence. | Requires future page accesses, so it mainly serves as a benchmark. |
| First Fit | Stops at the first suitable block. | Can leave small gaps near the start of memory. |
| Best Fit | Leaves the smallest remainder in the selected block. | A simple implementation scans all blocks and may leave unusably small gaps. |
| Worst Fit | Leaves the largest remainder among the candidate blocks. | Can consume the only block large enough for a later request. |
| Readers–Writers | Allows concurrent reads while giving a writer exclusive access. | A continuous stream of readers can starve writers in this reader-preference version. |
| Bounded Producer–Consumer | Prevents buffer overflow and underflow while preserving FIFO order. | A full buffer blocks the producer. An empty buffer blocks the consumer. |
