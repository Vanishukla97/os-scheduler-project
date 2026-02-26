#include <iostream>
#include <vector>
#include "process.h"
#include "multicore.h"
#include "deadlock.h"
using namespace std;

void fcfs(vector<Process>);
void sjf(vector<Process>);
void priorityScheduling(vector<Process>);
void roundRobin(vector<Process>, int);

int main() {
    int choice;
    vector<Process> processes = {
        {1,0,5,5,2},
        {2,1,3,3,1},
        {3,2,8,8,3}
    };

    cout << "\n1.FCFS\n2.SJF\n3.Priority\n4.Round Robin\n5.Multi-Core\n6.Deadlock\nChoice: ";
    cin >> choice;

    if (choice == 1) fcfs(processes);
    else if (choice == 2) sjf(processes);
    else if (choice == 3) priorityScheduling(processes);
    else if (choice == 4) roundRobin(processes, 2);
    else if (choice == 5) multiCoreScheduling(processes, 2);
    else cout << "Deadlock handled separately\n";

    return 0;
}
