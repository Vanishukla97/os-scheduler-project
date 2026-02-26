#include <iostream>
#include <vector>
#include <queue>
#include "multicore.h"
using namespace std;

struct Core {
    int id;
    int busyUntil;
};

void multiCoreScheduling(vector<Process> processes, int cores) {
    vector<Core> cpu(cores);
    queue<int> ready;

    int time = 0, completed = 0, n = processes.size();

    for (int i = 0; i < cores; i++) {
        cpu[i] = {i, 0};
    }

    cout << "\n--- Multi-Core FCFS Scheduling ---\n";

    while (completed != n) {

        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime == time)
                ready.push(i);
        }

        for (int c = 0; c < cores; c++) {
            if (cpu[c].busyUntil <= time && !ready.empty()) {
                int p = ready.front();
                ready.pop();

                cpu[c].busyUntil = time + processes[p].burstTime;
                processes[p].completionTime = cpu[c].busyUntil;
                processes[p].turnaroundTime =
                    processes[p].completionTime -
                    processes[p].arrivalTime;
                processes[p].waitingTime =
                    processes[p].turnaroundTime -
                    processes[p].burstTime;

                completed++;

                cout << "Core " << c
                     << " executed P" << processes[p].pid
                     << " till time " << cpu[c].busyUntil << endl;
            }
        }

        time++;
    }
}
