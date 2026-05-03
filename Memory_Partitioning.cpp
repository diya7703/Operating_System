#include <iostream>
#include <algorithm>
using namespace std;

// FIRST FIT
void firstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    fill(allocation, allocation + n, -1);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                break;
            }
        }
    }

    cout << "\nFirst Fit Allocation:\n";
    for (int i = 0; i < n; i++)
        cout << "Process " << i << " -> "
             << (allocation[i] != -1 ? "Block " + to_string(allocation[i]) : "Not Allocated") << endl;
}

// NEXT FIT
void nextFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    fill(allocation, allocation + n, -1);
    int lastPos = 0;

    for (int i = 0; i < n; i++) {
        int j = lastPos;
        while (true) {
            if (blockSize[j] >= processSize[i]) {
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                lastPos = j;
                break;
            }
            j = (j + 1) % m;
            if (j == lastPos) break;
        }
    }

    cout << "\nNext Fit Allocation:\n";
    for (int i = 0; i < n; i++)
        cout << "Process " << i << " -> "
             << (allocation[i] != -1 ? "Block " + to_string(allocation[i]) : "Not Allocated") << endl;
}

// BEST FIT
void bestFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    fill(allocation, allocation + n, -1);

    for (int i = 0; i < n; i++) {
        int bestIdx = -1;
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                if (bestIdx == -1 || blockSize[j] < blockSize[bestIdx])
                    bestIdx = j;
            }
        }
        if (bestIdx != -1) {
            allocation[i] = bestIdx;
            blockSize[bestIdx] -= processSize[i];
        }
    }

    cout << "\nBest Fit Allocation:\n";
    for (int i = 0; i < n; i++)
        cout << "Process " << i << " -> "
             << (allocation[i] != -1 ? "Block " + to_string(allocation[i]) : "Not Allocated") << endl;
}

// WORST FIT
void worstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    fill(allocation, allocation + n, -1);

    for (int i = 0; i < n; i++) {
        int worstIdx = -1;
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                if (worstIdx == -1 || blockSize[j] > blockSize[worstIdx])
                    worstIdx = j;
            }
        }
        if (worstIdx != -1) {
            allocation[i] = worstIdx;
            blockSize[worstIdx] -= processSize[i];
        }
    }

    cout << "\nWorst Fit Allocation:\n";
    for (int i = 0; i < n; i++)
        cout << "Process " << i << " -> "
             << (allocation[i] != -1 ? "Block " + to_string(allocation[i]) : "Not Allocated") << endl;
}

int main() {
    int m, n;

    cout << "Enter number of memory blocks: ";
    cin >> m;

    cout << "Enter number of processes: ";
    cin >> n;

    int blockSize[m], processSize[n];
    cout << "Enter block sizes:\n";
    for (int i = 0; i < m; i++) cin >> blockSize[i];

    cout << "Enter process sizes:\n";
    for (int i = 0; i < n; i++) cin >> processSize[i];

    int b1[m], b2[m], b3[m], b4[m];
    copy(blockSize, blockSize + m, b1);
    copy(blockSize, blockSize + m, b2);
    copy(blockSize, blockSize + m, b3);
    copy(blockSize, blockSize + m, b4);

    firstFit(b1, m, processSize, n);
    nextFit(b2, m, processSize, n);
    bestFit(b3, m, processSize, n);
    worstFit(b4, m, processSize, n);

    return 0;
}
