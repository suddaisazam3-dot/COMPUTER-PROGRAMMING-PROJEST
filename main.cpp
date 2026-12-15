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

// ---- Function declarations ----
int readInt(const char *prompt, int low, int high);   // defined in Abdihamid's file
double dailyCost(const Appliance *a);
void showSuggestions(Appliance list[], int count);
void showTrend(double first, double last);
void showMonthly(Appliance list[], int count, double bills[]);
void showDaily(double days[], int count);


double dailyCost(const Appliance *a) {
    double kw = a->watts / 1000;
    double normalHours = a->hours - a->peakHours;
    return kw * (normalHours * NORMAL_RATE + a->peakHours * PEAK_RATE);
}

void showSuggestions(Appliance list[], int count) {
    if (count == 0) {
        cout << "\nNo appliances recorded yet.\n";
        return;
    }
    cout << "\n1) Cut cost by 20%\n2) Cut cost by 40%\n3) Cut cost by 50%\n";
    int option = readInt("Choose (1-3): ", 1, 3);

    double cut = 0.5;
    if (option == 1) cut = 0.2;
    else if (option == 2) cut = 0.4;

    cout << fixed << setprecision(2);
    for (int i = 0; i < count; i++) {
        Appliance *a = &list[i];
        double kw = a->watts / 1000;
        double current = dailyCost(a);
        double target = current * (1 - cut);
        double peakCost = a->peakHours * kw * PEAK_RATE;

        double newPeak, newTotal;
        if (target <= peakCost) {
            newPeak = target / (kw * PEAK_RATE);
            newTotal = newPeak;
        } else {
            newPeak = a->peakHours;
            newTotal = newPeak + (target - peakCost) / (kw * NORMAL_RATE);
        }
        cout << a->name << ": cost " << current << " -> " << target
             << " | total hours " << newTotal << " (peak " << newPeak << ")\n";
    }
}

void showTrend(double first, double last) {
    double score = 0;
    if (first > 0) score = (first - last) / first * 100;
    cout << "Progress score: " << score << "\n";
    if (score > 0) cout << "Status: PROGRESSING\n";
    else if (score < 0) cout << "Status: NOT PROGRESSING\n";
    else cout << "Status: UNCHANGED\n";
}

void showMonthly(Appliance list[], int count, double bills[]) {
    cout << fixed << setprecision(2);
    double total = 0;
    for (int i = 0; i < count; i++) {
        double monthCost = dailyCost(&list[i]) * 30;
        cout << list[i].name << ": " << monthCost << " per month\n";
        total += monthCost;
    }
    if (count > 0) cout << "Total appliance cost per month: " << total << "\n";

    int found = 0;
    double first = 0, last = 0;
    for (int m = 1; m <= 12; m++) {
        if (bills[m] >= 0) {
            cout << "Month " << m << " bill: " << bills[m] << "\n";
            if (found == 0) first = bills[m];
            last = bills[m];
            found++;
        }
    }
    if (found >= 2) showTrend(first, last);
    else cout << "Record at least 2 monthly bills to see progress.\n";
}

void showDaily(double days[], int count) {
    if (count == 0) {
        cout << "\nNo daily costs recorded yet.\n";
        return;
    }
    cout << fixed << setprecision(2);
    for (int i = 0; i < count; i++)
        cout << "Day #" << i + 1 << ": " << days[i] << "\n";

    if (count >= 2) showTrend(days[0], days[count - 1]);
    else cout << "Record at least 2 days to see progress.\n";
}