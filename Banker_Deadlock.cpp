#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resource types: ";
    cin >> m;

    int alloc[n][m], max[n][m], need[n][m], avail[m];
    bool finish[n] = {0};

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Maximum Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> max[i][j];

    cout << "\nEnter Available Resources:\n";
    for (int i = 0; i < m; i++)
        cin >> avail[i];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    int count = 0;
    bool found;

    while (count < n) {
        found = false;

        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool possible = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        possible = false;
                        break;
                    }
                }

                if (possible) {
                    for (int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];

                    finish[i] = true;
                    found = true;
                    count++;

                    cout << "Process P" << i << " has completed.\n";
                }
            }
        }

        if (!found) break;
    }


    bool deadlock = false;
    cout << "\nProcesses in Deadlock: ";
    for (int i = 0; i < n; i++) {
        if (!finish[i]) {
            cout << "P" << i << " ";
            deadlock = true;
        }
    }

    if (!deadlock)
        cout << "None (System is in a safe state)";

    cout << endl;

    return 0;
}
