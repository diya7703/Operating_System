#include <iostream>
#include <vector>
#include <limits>
using namespace std;

int findOptimal(int pages[], int n, vector<int> &frames, int index) {
    int pos = -1, farthest = index;

    for (int i = 0; i < frames.size(); i++) {
        int j;
        for (j = index; j < n; j++) {
            if (frames[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    pos = i;
                }
                break;
            }
        }
        if (j == n) return i;
    }

    return (pos == -1) ? 0 : pos;
}

int main() {
    int n, f;
    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];
    cout << "Enter page sequence: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    vector<int> frames;
    int faults = 0;

    for (int i = 0; i < n; i++) {
        bool found = false;

        for (int j = 0; j < frames.size(); j++) {
            if (frames[j] == pages[i]) {
                found = true;
                break;
            }
        }

        if (!found) {
            if (frames.size() < f)
                frames.push_back(pages[i]);
            else {
                int pos = findOptimal(pages, n, frames, i + 1);
                frames[pos] = pages[i];
            }
            faults++;
        }

        cout << "Frames: ";
        for (int x : frames) cout << x << " ";
        cout << endl;
    }

    cout << "Total Page Faults = " << faults << endl;

    return 0;
}
