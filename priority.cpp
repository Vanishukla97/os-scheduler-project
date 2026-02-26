#include <iostream>
#include <vector>
#include <climits>
#include "process.h"
#include "metrics.h"
using namespace std;

void priorityScheduling(vector<Process> processes) {
    int time = 0, completed = 0, n = processes.size();

    cout << "\n--- Priority Scheduling (Aging Enabled) ---\n";

    for (auto &p : processes)
        p.waitingSince = p.arrivalTime;

    while (completed != n) {
        int best = -1, highest = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= time &&
                processes[i].remainingTime > 0) {

                int effectivePriority =
                    processes[i].priority -
                    (time - processes[i].waitingSince) / 5;

                if (effectivePriority < highest) {
                    highest = effectivePriority;
                    best = i;
                }
            }
        }

        if (best == -1) {
            time++;
            continue;
        }

        processes[best].remainingTime--;
        time++;

        if (processes[best].remainingTime == 0) {
            completed++;
            processes[best].completionTime = time;
            processes[best].turnaroundTime =
                time - processes[best].arrivalTime;
            processes[best].waitingTime =
                processes[best].turnaroundTime -
                processes[best].burstTime;
        }
    }

    calculateMetrics(processes, time);
}
