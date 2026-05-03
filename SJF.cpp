#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[n], bt[n], wt[n], tat[n];

    cout << "\nEnter Burst Time for each process:\n";
    for (int i = 0; i < n; i++) {
        pid[i] = i+1;
        cout << "P" << i+1 << ": ";
        cin >> bt[i];
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bt[j] < bt[i]) {
                swap(bt[i], bt[j]);
                swap(pid[i], pid[j]);
            }
        }
    }

    wt[0] = 0;
    for (int i = 1; i < n; i++) {
        wt[i] = 0;
        for (int j = 0; j < i; j++) {
            wt[i] += bt[j];
        }
    }

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
    }

    cout << "\n---------------------------------------\n";
    cout << "Process\tBurst Time\tWaiting Time\tTurnaround Time\n";
    cout << "---------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t" << bt[i] << "\t\t"
             << wt[i] << "\t\t" << tat[i] << "\n";
    }
    cout << "---------------------------------------\n";

    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    cout << "\nAverage Waiting Time: " << avg_wt / n << endl;
    cout << "Average Turnaround Time: " << avg_tat / n << endl;

    return 0;
}

