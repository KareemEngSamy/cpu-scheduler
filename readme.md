# CPU Scheduler Simulator 

A C++ console app that simulates classic CPU scheduling algorithms and prints a text Gantt chart.

## Algorithms
- First-Come, First-Served (FCFS)
- Shortest Job First (SJF) - preemptive and non-preemptive
- Priority scheduling - preemptive and non-preemptive
- Round Robin (RR)

## Features
- Text Gantt chart with time ranges
- Completion time table
- Average response, turnaround, and waiting time

## Build (Windows)
### Prerequisites
- C++17 compiler (MSVC or MinGW)

### Configure and build
```bash
g++ -std=c++17 -I include main.cpp src/scheduler.cpp src/sjf_non_preemptive.cpp src/sjf_preemptive.cpp src/priority_non_preemtive.cpp src/priority_preemtive.cpp src/fcfs.cpp src/rr_scheduler.cpp -o OS_DEMO.exe
```

Run the app:

```bash
OS_DEMO.exe
```

## Usage
1. Choose a scheduler and set the process count.
2. Enter process data (arrival, burst, and priority if required).
3. For Round Robin, enter the quantum.
4. Read the printed timeline, completion times, and averages.
5. Type "exit" when prompted to quit, or press Enter to run again.


## Project Structure
- include/ : scheduler interfaces and algorithm headers
- src/ : scheduler implementations
- main.cpp : CLI entry point
