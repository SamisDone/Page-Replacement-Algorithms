#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <iomanip>
using namespace std;

// Function to print current frames
void printFrames(const list<int>& frames, int capacity) {
    int count = 0;
    for (int f : frames) {
        cout << setw(3) << f;
        count++;
    }
    while (count < capacity) {
        cout << setw(3) << "-";
        count++;
    }
}

int LRU(int pages[], int n, int capacity) {
    unordered_map<int, list<int>::iterator> pageMap; // maps page -> iterator in list
    list<int> frames; // most recently used at back
    int pageFaults = 0;

    cout << "\nPage\tFrames\t\tStatus\n";
    cout << "------------------------------\n";

    for (int i = 0; i < n; ++i) {
        cout << setw(4) << pages[i] << "\t";

        // Page is already in frames → Hit
        if (pageMap.find(pages[i]) != pageMap.end()) {
            frames.erase(pageMap[pages[i]]);
            frames.push_back(pages[i]);
            pageMap[pages[i]] = prev(frames.end());

            printFrames(frames, capacity);
            cout << "\tHit\n";
        }
        // Page Fault
        else {
            pageFaults++;
            // If frame is full, remove LRU
            if (frames.size() == capacity) {
                int lru = frames.front();
                frames.pop_front();
                pageMap.erase(lru);
            }

            // Insert current page
            frames.push_back(pages[i]);
            pageMap[pages[i]] = prev(frames.end());

            printFrames(frames, capacity);
            cout << "\tPage Fault\n";
        }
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

    int faults = LRU(pages, n, capacity);
    cout << "\nTotal Page Faults = " << faults << endl;

    delete[] pages;
    return 0;
}

