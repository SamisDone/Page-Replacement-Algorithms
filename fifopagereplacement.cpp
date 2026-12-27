#include <iostream>
#include <unordered_set>
#include <queue>
#include <vector>
#include <iomanip>
using namespace std;

// Function to print the current memory state (frames)
void printFrames(queue<int> q, int capacity) {
    vector<int> temp;
    while (!q.empty()) {
        temp.push_back(q.front());
        q.pop();
    }

    for (int frame : temp) {
        cout << setw(3) << frame;
    }

    // Fill with empty slots if needed
    for (int i = temp.size(); i < capacity; ++i)
        cout << setw(3) << "-";
}

int pageFaults(int pages[], int n, int capacity) {
    unordered_set<int> s;       // Set to represent current pages in memory
    queue<int> indexes;         // Queue to represent order for FIFO
    int page_faults = 0;

    cout << "\nPage\tFrames\t\tStatus\n";
    cout << "------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << setw(4) << pages[i] << "\t";

        if (s.find(pages[i]) == s.end()) { // Page Fault
            if (s.size() == capacity) {
                int oldest = indexes.front();
                indexes.pop();
                s.erase(oldest);
            }

            s.insert(pages[i]);
            indexes.push(pages[i]);
            printFrames(indexes, capacity);
            cout << "\tPage Fault";
            page_faults++;
        } else { // Page Hit
            printFrames(indexes, capacity);
            cout << "\tHit";
        }

        cout << endl;
    }

    return page_faults;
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

    int faults = pageFaults(pages, n, capacity);
    cout << "\nTotal Page Faults = " << faults << endl;

    delete[] pages;
    return 0;
}
