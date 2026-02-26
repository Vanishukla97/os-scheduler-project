#include <iostream>
#include <vector>
#include <climits>
#include "process.h"
#include "metrics.h"
using namespace std;

void sjf(vector<Process> processes) {
    int time = 0, completed = 0, n = processes.size();

    cout << "\n--- SJF (Preemptive) ---\n";

    while (completed != n) {
        int idx = -1, mn = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= time &&
                processes[i].remainingTime > 0 &&
                processes[i].remainingTime < mn) {
                mn = processes[i].remainingTime;
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        processes[idx].remainingTime--;
        time++;

        if (processes[idx].remainingTime == 0) {
            completed++;
            processes[idx].completionTime = time;
            processes[idx].turnaroundTime =
                time - processes[idx].arrivalTime;
            processes[idx].waitingTime =
                processes[idx].turnaroundTime -
                processes[idx].burstTime;
        }
    }

    calculateMetrics(processes, time);
}
