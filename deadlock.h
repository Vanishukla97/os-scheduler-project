#ifndef DEADLOCK_H
#define DEADLOCK_H

#include <vector>
using namespace std;

bool isSafeState(vector<vector<int>>& alloc,
                 vector<vector<int>>& max,
                 vector<int>& avail);

#endif
