#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct Appliance {
    char name[30];
    float watts, hours, peakHours;
};

// Reads a number and repeats until it is within range
float readNumber(const char *message, float low, float high) {
    float x;
    cout << message;
    while (!(cin >> x) || x < low || x > high) {
        if (cin.eof()) return low;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid, try again: ";
    }
    return x;
}

void input(Appliance *a) {
    cout << "\nName (one word): ";
    cin >> setw(30) >> a->name;
    a->watts = readNumber("Power in watts: ", 1, 10000);
    a->hours = readNumber("Hours used per day: ", 0, 24);
    a->peakHours = readNumber("Of these, peak hours: ", 0, a->hours < 4 ? a->hours : 4);
}

float units(const Appliance *a) {   // kWh per day
    return a->watts * a->hours / 1000;
}

int main() {
    const float NORMAL = 40, PEAK = 50;   // example prices per unit
    Appliance list[10];
    int n = (int)readNumber("How many appliances (1-10)? ", 1, 10);
    for (int i = 0; i < n; i++) input(&list[i]);

    ofstream file("report.txt");   // bonus: file handling
    float total = 0;
    int top = 0;
    cout << "\n--- Daily Report ---\n";
    for (int i = 0; i < n; i++) {
        Appliance *a = &list[i];
        float peakUnits = a->watts * a->peakHours / 1000;
        float cost = (units(a) - peakUnits) * NORMAL + peakUnits * PEAK;
        total += cost;
        if (units(a) > units(&list[top])) top = i;

        cout << a->name << ": " << units(a) << " units, Rs " << cost << "\n";
        file << a->name << ": " << units(a) << " units, Rs " << cost << "\n";
        if (peakUnits > 0)
            cout << "  Tip: move out of peak hours, save Rs "
                 << peakUnits * (PEAK - NORMAL) << " per day\n";
    }
    cout << "Total cost per day: Rs " << total << "\n";
    cout << "Highest consumer: " << list[top].name << "\n";
    file << "Total: Rs " << total << "\n";
    return 0;
}
