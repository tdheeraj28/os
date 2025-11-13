#include <iostream>
using namespace std;

int main() {
    int n, i, qt, rem[10], at[10], bt[10];
    float totalWT = 0, totalTAT = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    for (i = 0; i < n; i++) {
        cout << "\nArrival time of P" << i + 1 << ": ";
        cin >> at[i];
        cout << "Burst time of P" << i + 1 << ": ";
        cin >> bt[i];
        rem[i] = bt[i]; // copy burst time
    }

    cout << "\nEnter Time Quantum: ";
    cin >> qt;

    int time = 0, done = 0;

    while (done < n) {
        bool allDone = true;
        for (i = 0; i < n; i++) {
            if (rem[i] > 0 && at[i] <= time) {
                allDone = false;
                if (rem[i] > qt) {
                    time += qt;
                    rem[i] -= qt;
                } else {
                    time += rem[i];
                    totalWT += time - at[i] - bt[i];
                    totalTAT += time - at[i];
                    rem[i] = 0;
                    done++;
                }
            }
        }
        if (allDone) time++; // if no process is ready
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n << endl;
    return 0;
}

