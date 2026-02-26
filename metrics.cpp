#include <iostream>
#include "metrics.h"
using namespace std;

void calculateMetrics(vector<Process>& processes, int totalTime) {
    float avgWT = 0, avgTAT = 0;

    for (auto &p : processes) {
        avgWT += p.waitingTime;
        avgTAT += p.turnaroundTime;
    }

    avgWT /= processes.size();
    avgTAT /= processes.size();

    float cpuUtil = (totalTime > 0)
        ? (totalTime * 1.0 / (totalTime + 1)) * 100
        : 0;

    float throughput = processes.size() * 1.0 / totalTime;

    cout << "\nAverage Waiting Time: " << avgWT;
    cout << "\nAverage Turnaround Time: " << avgTAT;
    cout << "\nCPU Utilization: " << cpuUtil << "%";
    cout << "\nThroughput: " << throughput << " processes/unit time\n";
}
