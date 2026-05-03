#include <iostream>
#include <limits.h>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[n], at[n], bt[n], rt[n];
    int wt[n], tat[n], completed = 0, time = 0;

    cout << "\nEnter Arrival Time and Burst Time for each process:\n";
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "P" << i+1 << " Arrival Time: ";
        cin >> at[i];
        cout << "P" << i+1 << " Burst Time: ";
        cin >> bt[i];
        rt[i] = bt[i];
    }

    while (completed != n) {
        int shortest = -1;
        int min_rt = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] < min_rt && rt[i] > 0) {
                shortest = i;
                min_rt = rt[i];
            }
        }

        if (shortest == -1) {
            time++;
            continue;
        }

        rt[shortest]--;

        if (rt[shortest] == 0) {
            completed++;
            int finish_time = time + 1;

            tat[shortest] = finish_time - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }

        time++;
    }

    cout << "\n--------------------------------------------------\n";
    cout << "Process\tAT\tBT\tWaiting Time\tTurnaround Time\n";
    cout << "--------------------------------------------------\n";

    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t" << at[i] << "\t" << bt[i]
             << "\t" << wt[i] << "\t\t" << tat[i] << endl;

        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    cout << "--------------------------------------------------\n";
    cout << "Average Waiting Time: " << avg_wt / n << endl;
    cout << "Average Turnaround Time: " << avg_tat / n << endl;

    return 0;
}
