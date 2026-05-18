#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include <fcfs.h>
#include <rr_scheduler.h>
#include <sjf_non_preemptive.h>
#include <sjf_preemptive.h>
#include <priority_non_preemtive.h>
#include <priority_preemtive.h>

using namespace std;

struct Segment {
    int pid;
    int start;
    int end;
};

static int readInt(const string& prompt, int minValue) {
    while (true) {
        cout << prompt;
        int value = 0;
        if (cin >> value && value >= minValue) {
            return value;
        }
        cout << "Please enter a number >= " << minValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

static Scheduler* createScheduler(int choice, int quantum) {
    switch (choice) {
    case 1: return new FCFS_Scheduler();
    case 2: return new SJF_NonPreemptive();
    case 3: return new SJF_Preemptive();
    case 4: return new priorityNonPreemtive();
    case 5: return new priorityPreemtive();
    case 6: return new RR_Scheduler(quantum);
    default: return new FCFS_Scheduler();
    }
}

static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        return "exit";
    }
    return line;
}

static void runSimulation() {
    cout << "CPU Scheduler Simulator\n";
    cout << "1) FCFS\n";
    cout << "2) SJF (non-preemptive)\n";
    cout << "3) SJF (preemptive)\n";
    cout << "4) Priority (non-preemptive)\n";
    cout << "5) Priority (preemptive)\n";
    cout << "6) Round Robin\n";

    int choice = readInt("Choose an algorithm (1-6): ", 1);
    while (choice < 1 || choice > 6) {
        choice = readInt("Choose an algorithm (1-6): ", 1);
    }

    int count = readInt("Number of processes: ", 1);
    int quantum = 0;
    if (choice == 6) {
        quantum = readInt("Round Robin quantum: ", 1);
    }

    bool needsPriority = (choice == 4 || choice == 5);
    vector<process> processes;
    processes.reserve(static_cast<size_t>(count));

    for (int i = 1; i <= count; ++i) {
        cout << "\nProcess P" << i << "\n";
        int arrival = readInt("  Arrival time: ", 0);
        int burst = readInt("  Burst time: ", 1);
        int priority = -1;
        if (needsPriority) {
            priority = readInt("  Priority (lower is higher priority): ", 1);
        }
        processes.emplace_back(i, arrival, burst, priority);
    }

    Scheduler* scheduler = createScheduler(choice, quantum);
    vector<bool> added(processes.size(), false);
    vector<Segment> timeline;

    int time = 0;
    int completed = 0;

    while (completed < count) {
        int arrived = 0;
        for (size_t i = 0; i < processes.size(); ++i) {
            if (processes[i].getArrivalTime() <= time) {
                arrived++;
                if (!added[i]) {
                    scheduler->addProcess(processes[i], processes[i].getArrivalTime());
                    added[i] = true;
                }
            }
        }

        int completedBefore = static_cast<int>(scheduler->getCompletedProcesses().size());
        int previousPid = scheduler->getCurrentProcess().getPid();
        int previousRemaining = scheduler->getCurrentProcess().getRemainingTime();

        scheduler->beginOperation(time);

        process current = scheduler->getCurrentProcess();
        int completedAfter = static_cast<int>(scheduler->getCompletedProcesses().size());
        completed = completedAfter;

        bool ranThisTick = false;
        if (current.getPid() != 0) {
            if (completedAfter > completedBefore) {
                ranThisTick = true;
            } else if (current.getPid() != previousPid) {
                ranThisTick = true;
            } else if (current.getRemainingTime() < previousRemaining) {
                ranThisTick = true;
            }
        }

        int pid = ranThisTick ? current.getPid() : 0;

        if (timeline.empty() || timeline.back().pid != pid) {
            timeline.push_back({pid, time, time + 1});
        } else {
            timeline.back().end += 1;
        }

        time++;
    }

    cout << "\nGantt chart (time ranges)\n";
    for (const auto& seg : timeline) {
        if (seg.pid == 0) {
            cout << "  idle: " << seg.start << " -> " << seg.end << "\n";
        } else {
            cout << "  P" << seg.pid << ": " << seg.start << " -> " << seg.end << "\n";
        }
    }

    auto completedList = scheduler->getCompletedProcesses();
    sort(completedList.begin(), completedList.end(),
         [](const process& a, const process& b) { return a.getPid() < b.getPid(); });

    cout << "\nCompletion times\n";
    for (const auto& p : completedList) {
        cout << "  P" << p.getPid() << ": " << p.getCompletionTime() << "\n";
    }

    scheduler->calculateAverageResponseTime();
    scheduler->calculateAverageTurnAroundTime();
    scheduler->calculateAverageWaitingTime();

    cout << fixed << setprecision(2);
    cout << "\nAverages\n";
    cout << "  Response: " << scheduler->getAverageResponseTime() << "\n";
    cout << "  Turnaround: " << scheduler->getAverageTurnAroundTime() << "\n";
    cout << "  Waiting: " << scheduler->getAverageWaitingTime() << "\n";

    delete scheduler;
}

int main() {
    while (true) {
        runSimulation();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string command = readLine("\nType 'exit' to quit, or press Enter to run again: ");
        if (command == "exit" || command == "quit") {
            break;
        }
        cout << "\n";
    }
    return 0;
}
