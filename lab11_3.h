#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct TrainTime {
    int h, m;
};

void AppendToFile(const string& filename);
void PrintFile(const string& filename);
void FindTrainsAfterTime(const string& filename, TrainTime t);