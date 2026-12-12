#include <iostream>
#include <iomanip>
using namespace std;

const int MAX_APP = 50;
const int MAX_DAYS = 365;
const double NORMAL_RATE = 40.0;
const double PEAK_RATE = 50.0;

struct Appliance {
    char name[30];
    double watts;
    double hours;
    double peakHours;
};

#include "record.cpp"
#include "analysis.cpp"

int main() {
    Appliance appliances[MAX_APP];
    double bills[13];
    double days[MAX_DAYS];
    int appCount = 0, dayCount = 0;

    for (int m = 0; m < 13; m++) bills[m] = -1;

    int choice = 0;
    while (choice != 4) {
        cout << "\n=== ENERGY TRACKER ===\n1) Record\n2) Suggestions\n3) Progress\n4) Exit\n";
        choice = readNumber("Choice: ", 1, 4);

        if (choice == 1) {
            int sub = 0;
            while (sub != 4) {
                cout << "\n-- RECORD --\n1) Monthly bill\n2) Appliances\n3) Daily cost\n4) Back\n";
                sub = readNumber("Choice: ", 1, 4);
                if (sub == 1) recordBill(bills);
                else if (sub == 2) recordAppliances(appliances, appCount);
                else if (sub == 3) recordDay(days, dayCount);
            }
        } else if (choice == 2) {
            showSuggestions(appliances, appCount);
        } else if (choice == 3) {
            int sub = 0;
            while (sub != 3) {
                cout << "\n-- PROGRESS --\n1) Monthly report\n2) Daily report\n3) Back\n";
                sub = readNumber("Choice: ", 1, 3);
                if (sub == 1) showMonthly(appliances, appCount, bills);
                else if (sub == 2) showDaily(days, dayCount);
            }
        }
    }
    cout << "Goodbye!\n";
    return 0;
}