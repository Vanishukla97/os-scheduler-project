#include <iostream>
#include <vector>
#include "process.h"
#include "metrics.h"
using namespace std;

void fcfs(vector<Process> processes) {
    int time = 0;

    cout << "\n--- FCFS Scheduling ---\n";

    for (auto &p : processes) {
        if (time < p.arrivalTime)
            time = p.arrivalTime;

        time += p.burstTime;
        p.completionTime = time;
        p.turnaroundTime = time - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;

        cout << "P" << p.pid
             << " WT=" << p.waitingTime
             << " TAT=" << p.turnaroundTime << endl;
    }

    calculateMetrics(processes, time);
}
