#include <iostream>
#include <vector>
#include <queue>
#include "process.h"
#include "metrics.h"
using namespace std;

void roundRobin(vector<Process> processes, int quantum) {
    queue<int> q;
    int time = 0, n = processes.size(), completed = 0;

    for (int i = 0; i < n; i++)
        q.push(i);

    cout << "\n--- Round Robin ---\n";

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        if (processes[i].remainingTime > 0) {
            int exec = min(quantum, processes[i].remainingTime);
            processes[i].remainingTime -= exec;
            time += exec;

            if (processes[i].remainingTime == 0) {
                completed++;
                processes[i].completionTime = time;
                processes[i].turnaroundTime =
                    time - processes[i].arrivalTime;
                processes[i].waitingTime =
                    processes[i].turnaroundTime -
                    processes[i].burstTime;
            } else {
                q.push(i);
            }
        }
    }

    calculateMetrics(processes, time);
}
