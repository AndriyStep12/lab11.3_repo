#include "lab11_3.h"

void AppendToFile(const string& filename) {
    ofstream fout(filename, ios::app); // Відкриття в режимі дозапису
    if (!fout) { cerr << "Error opening file!" << endl; return; }

    string dest, type;
    TrainTime t;

    cout << "Enter destination: "; cin >> dest;
    cout << "Enter type (Ordinary/Comfort/Express): "; cin >> type;
    cout << "Enter time (HH MM): "; cin >> t.h >> t.m;

    // Записуємо у текстовому форматі: Місто Тип Година Хвилина
    fout << dest << " " << type << " " << t.h << " " << t.m << endl;

    fout.close();
}

void PrintFile(const string& filename) {
    ifstream fin(filename);
    if (!fin) { cout << "File is empty or missing." << endl; return; }

    string dest, type;
    int h, m;

    cout << "--------------------------------------" << endl;
    cout << setw(15) << left << "Destination"
        << setw(10) << "Type" << "Time" << endl;
    cout << "--------------------------------------" << endl;

    while (fin >> dest >> type >> h >> m) {
        cout << setw(15) << left << dest
            << setw(10) << type
            << setfill('0') << setw(2) << h << ":" << setw(2) << m
            << setfill(' ') << endl;
    }
    fin.close();
    cout << endl;
}

void FindTrainsAfterTime(const string& filename, TrainTime limit) {
    ifstream fin(filename);
    if (!fin) return;

    string dest, type;
    int h, m;
    bool found = false;

    cout << "Trains departing after " << limit.h << ":" << limit.m << ":" << endl;

    while (fin >> dest >> type >> h >> m) {
        // Логіка порівняння часу
        if (h > limit.h || (h == limit.h && m > limit.m)) {
            cout << "- " << dest << " (" << type << ") at "
                << h << ":" << m << endl;
            found = true;
        }
    }
    if (!found) cout << "No trains found." << endl;
    fin.close();
}