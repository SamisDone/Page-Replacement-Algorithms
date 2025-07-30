#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

// Function to check if page exists in frames
bool isInFrames(int page, vector<int>& frames) {
    for (int f : frames)
        if (f == page) return true;
    return false;
}

// Function to find the index of the page to replace
int findOptimalIndex(vector<int>& frames, int pages[], int currentIndex, int n) {
    int farthest = currentIndex;
    int index = -1;

    for (int i = 0; i < frames.size(); i++) {
        int j;
        for (j = currentIndex + 1; j < n; j++) {
            if (frames[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    index = i;
                }
                break;
            }
        }

        // If a frame page is never used again, replace it immediately
        if (j == n) return i;
    }

    return (index == -1) ? 0 : index;
}

void printFrames(vector<int>& frames, int capacity) {
    for (int i = 0; i < capacity; ++i) {
        if (i < frames.size())
            cout << setw(3) << frames[i];
        else
            cout << setw(3) << "-";
    }
}

int optimalPageReplacement(int pages[], int n, int capacity) {
    vector<int> frames;
    int pageFaults = 0;

    cout << "\nPage\tFrames\t\tStatus\n";
    cout << "------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << setw(4) << pages[i] << "\t";

        if (isInFrames(pages[i], frames)) {
            printFrames(frames, capacity);
            cout << "\tHit\n";
            continue;
        }

        // Page fault
        if (frames.size() < capacity) {
            frames.push_back(pages[i]);
        } else {
            int replaceIndex = findOptimalIndex(frames, pages, i, n);
            frames[replaceIndex] = pages[i];
        }

        printFrames(frames, capacity);
        cout << "\tPage Fault\n";
        pageFaults++;
    }

    return pageFaults;
}

int main() {
    int n, capacity;

    cout << "Enter number of pages in reference string: ";
    cin >> n;

    int* pages = new int[n];
    cout << "Enter the page reference string (space-separated): ";
    for (int i = 0; i < n; i++) {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> capacity;

    int faults = optimalPageReplacement(pages, n, capacity);
    cout << "\nTotal Page Faults = " << faults << endl;

    delete[] pages;
    return 0;
}

