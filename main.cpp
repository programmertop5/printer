#include <iostream>
#include <string>
#include <ctime>
using namespace std;

class QueuePriority
{
    int* items;
    int* priorityArray;
    int maxSize;
    int currentSize;
public:
    QueuePriority(int size) {
        maxSize = size;
        currentSize = 0;
        items = new int[maxSize];
        priorityArray = new int[maxSize];
    }

    ~QueuePriority() {
        delete[] items;
        delete[] priorityArray;
    }

    void Add(int item, int priority = 0) {
        if (!IsFull()) {
            items[currentSize] = item;
            priorityArray[currentSize] = priority;
            currentSize++;
        }
        else {
            cout << "Queue is full!" << endl;
        }
    }

    int Extract() {
        if (!IsEmpty()) {
            int maxPri = priorityArray[0];
            int maxPriPos = 0;
            for (int i = 1; i < currentSize; i++) {
                if (priorityArray[i] > maxPri) {
                    maxPri = priorityArray[i];
                    maxPriPos = i;
                }
            }
            int item = items[maxPriPos];

            for (int i = maxPriPos; i < currentSize - 1; i++) {
                items[i] = items[i + 1];
                priorityArray[i] = priorityArray[i + 1];
            }
            currentSize--;
            return item;
        }
        return 0;
    }

    void Clear() { 
        currentSize = 0; 
    }

    bool IsEmpty() { 
        return currentSize == 0; 
    }

    bool IsFull() { 
        return currentSize == maxSize; 
    }

    int getCount() {
        return currentSize; 
    }

    void Print() {
        cout << "Current size: " << currentSize << endl;
        cout << "(priority|item):" << endl;
        for (int i = 0; i < currentSize; i++) {
            cout << "(" << priorityArray[i] << "|" << items[i] << ")" << endl;
        }
        cout << endl;
    }
};

struct PrintJob {
    string user;
    string timeStr; 
};


class PrintStats {
    PrintJob* stats;
    int maxSize;
    int currentSize;
public:
    PrintStats(int size) {
        maxSize = size;
        currentSize = 0;
        stats = new PrintJob[maxSize];
    }

    ~PrintStats() {
        delete[] stats;
    }

    string GetCurrentTime() {
        time_t now = time(nullptr);
        return string(ctime(&now)); 
    }

    void Add(const string& user) {
        if (currentSize < maxSize) {
            stats[currentSize].user = user;
            stats[currentSize].timeStr = GetCurrentTime();
            currentSize++;
        }
        else {
            cout << "Statistics list is full!" << endl;
        }
    }

    void Print() {
        cout << "\n--- Print Statistics ---\n";
        for (int i = 0; i < currentSize; i++) {
            cout << "User: " << stats[i].user
                << ", Time: " << stats[i].timeStr;
        }
        cout << "------------------------\n";
    }
};

int main() {
    QueuePriority printerQueue(10); 
    PrintStats stats(20);            

    int choice;
    do {
        cout << "\n1. Add print job\n2. Process print job\n3. Show printer queue\n4. Show print statistics\n0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            string user;
            int priority;
            int document;

            cout << "Enter user name: ";
            cin >> user;
            cout << "Enter document number: ";
            cin >> document;
            cout << "Enter priority (higher = more important): ";
            cin >> priority;

            printerQueue.Add(document, priority);
            stats.Add(user);

            cout << "Job added for user " << user << " with priority " << priority << endl;
        }
        else if (choice == 2) {
            if (!printerQueue.IsEmpty()) {
                int doc = printerQueue.Extract();
                cout << "Printing document #" << doc << endl;
            }
            else {
                cout << "Printer queue is empty!" << endl;
            }
        }
        else if (choice == 3) {
            printerQueue.Print();
        }
        else if (choice == 4) {
            stats.Print();
        }

    } while (choice != 0);

    return 0;
}
