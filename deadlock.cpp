#include "deadlock.h"
using namespace std;

bool isSafeState(vector<vector<int>>& alloc,
                 vector<vector<int>>& max,
                 vector<int>& avail) {

    int n = alloc.size(), m = avail.size();
    vector<vector<int>> need(n, vector<int>(m));
    vector<bool> finish(n, false);
    vector<int> work = avail;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool ok = true;
                for (int j = 0; j < m; j++)
                    if (need[i][j] > work[j])
                        ok = false;

                if (ok) {
                    for (int j = 0; j < m; j++)
                        work[j] += alloc[i][j];
                    finish[i] = true;
                }
            }
        }
    }

    for (bool f : finish)
        if (!f) return false;

    return true;
}
