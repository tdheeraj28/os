#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int at[10], bt[10], ct[10], wt[10], tat[10], done[10] = {0};
    double totalWT = 0, totalTAT = 0;
    
    for (int i = 0; i < n; i++) {
        cout << "\nArrival time of P" << i + 1 << ": ";
        cin >> at[i];
        cout << "Burst time of P" << i + 1 << ": ";
        cin >> bt[i];
    }

    int time = 0, completed = 0;

    while (completed < n) {
        int idx = -1, minBT = 9999;

        // find process with shortest burst time that has arrived
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && done[i] == 0 && bt[i] < minBT) {
                minBT = bt[i];
                idx = i;
            }
        }

        if (idx == -1) { // no process yet
            time++;
            continue;
        }

        time += bt[idx];
        ct[idx] = time;
        tat[idx] = ct[idx] - at[idx];
        wt[idx] = tat[idx] - bt[idx];

        totalWT += wt[idx];
        totalTAT += tat[idx];
        done[idx] = 1;
        completed++;
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n << endl;

    return 0;
}

