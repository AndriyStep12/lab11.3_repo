#include "lab11_3.h"

int main() {
    string filename;
    cout << "Enter filename for schedule: "; cin >> filename;

    int choice;
    do {
        cout << "\n1. Add Train\n2. View Schedule\n3. Find by Time\n0. Exit\n> ";
        cin >> choice;
        switch (choice) {
        case 1: AppendToFile(filename); break;
        case 2: PrintFile(filename); break;
        case 3: {
            TrainTime t;
            cout << "Enter time limit (HH MM): "; cin >> t.h >> t.m;
            FindTrainsAfterTime(filename, t);
            break;
        }
        }
    } while (choice != 0);

    return 0;
}