#include <bits/stdc++.h>
using namespace std;

// Function for FCFS Page Replacement
void FCFS(vector<int> pages, int frames) {
    cout << "\n--- FCFS Page Replacement ---\n";
    vector<int> frame;
    int pageFaults = 0;

    for (int page : pages) {
        if (find(frame.begin(), frame.end(), page) == frame.end()) {
            if (frame.size() < frames)
                frame.push_back(page);
            else {
                frame.erase(frame.begin());
                frame.push_back(page);
            }
            pageFaults++;
        }

        for (int x : frame) cout << x << " ";
        cout << "\n";
    }

    cout << "Total Page Faults (FCFS): " << pageFaults << "\n";
}

// Function for Optimal Page Replacement
void Optimal(vector<int> pages, int frames) {
    cout << "\n--- Optimal Page Replacement ---\n";
    vector<int> frame;
    int pageFaults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];

        if (find(frame.begin(), frame.end(), page) == frame.end()) {
            if (frame.size() < frames)
                frame.push_back(page);
            else {
                int farthest = i + 1, idx = -1;

                for (int j = 0; j < frame.size(); j++) {
                    int nextUse = INT_MAX;
                    for (int k = i + 1; k < pages.size(); k++) {
                        if (pages[k] == frame[j]) {
                            nextUse = k;
                            break;
                        }
                    }
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        idx = j;
                    }
                }

                if (idx == -1) idx = 0;
                frame[idx] = page;
            }
            pageFaults++;
        }

        for (int x : frame) cout << x << " ";
        cout << "\n";
    }

    cout << "Total Page Faults (Optimal): " << pageFaults << "\n";
}

// Function for LRU Page Replacement
void LRU(vector<int> pages, int frames) {
    cout << "\n--- LRU Page Replacement ---\n";
    vector<int> frame;
    int pageFaults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];

        if (find(frame.begin(), frame.end(), page) == frame.end()) {
            if (frame.size() < frames)
                frame.push_back(page);
            else {
                int farthest = i - 1, idx = -1;

                for (int j = 0; j < frame.size(); j++) {
                    int nextUse = INT_MAX;
                    for (int k = i - 1; k >= 0; k--) {
                        if (pages[k] == frame[j]) {
                            nextUse = k;
                            break;
                        }
                    }
                    if (nextUse < farthest) {
                        farthest = nextUse;
                        idx = j;
                    }
                }

                if (idx == -1) idx = 0;
                frame[idx] = page;
            }
            pageFaults++;
        }

        for (int x : frame) cout << x << " ";
        cout << "\n";
    }

    cout << "Total Page Faults (Optimal): " << pageFaults << "\n";
}

int main() {
    vector<int> pages = {1, 2, 1, 5, 1, 5, 4, 1, 2, 2, 1, 4, 3, 4, 5, 2, 1};
    int frames = 3;

    cout << "Page Reference String: ";
    for (int p : pages) cout << p << " ";
    cout << "\nFrame Size: " << frames << "\n";

    FCFS(pages, frames);
    Optimal(pages, frames);
    LRU(pages, frames);

    return 0;
}
