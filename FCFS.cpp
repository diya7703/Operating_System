#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int burst[n], arrival[n], waiting[n], turnaround[n], start[n], completion[n];
    string process[n];


    cout << "\nEnter Arrival Time and Burst Time for each process:\n";
    for (int i = 0; i < n; i++) {
        process[i] = "P" + to_string(i + 1);
        cout << process[i] << " Arrival Time: ";
        cin >> arrival[i];
        cout << process[i] << " Burst Time: ";
        cin >> burst[i];
    }


    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arrival[i] > arrival[j]) {
                swap(arrival[i], arrival[j]);
                swap(burst[i], burst[j]);
                swap(process[i], process[j]);
            }
        }
    }


    if (start[0] < arrival[0])
        start[0] = arrival[0];
    completion[0] = start[0] + burst[0];
    turnaround[0] = completion[0] - arrival[0];
    waiting[0] = turnaround[0] - burst[0];

    for (int i = 1; i < n; i++) {

        start[i] = max(completion[i - 1], arrival[i]);
        completion[i] = start[i] + burst[i];z
        turnaround[i] = completion[i] - arrival[i];
        waiting[i] = turnaround[i] - burst[i];
    }


    cout << "\nProcess\tArrival\tBurst\tStart\tCompletion\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        cout << process[i] << "\t" << arrival[i] << "\t"
             << burst[i] << "\t" << start[i] << "\t"
             << completion[i] << "\t\t" << waiting[i] << "\t"
             << turnaround[i] << endl;
    }


    cout << "\n\nGantt Chart:\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << "|  " << process[i] << "  ";
    }
    cout << "|\n--------------------------------------------------\n";

    cout << start[0];
    for (int i = 0; i < n; i++) {
        cout << setw(7) << completion[i];
    }
    cout << endl;

    return 0;
}
