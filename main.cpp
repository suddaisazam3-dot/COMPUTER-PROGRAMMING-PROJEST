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


double dailyCost(const Appliance *a);
void showSuggestions(Appliance list[], int count);
void showTrend(double first, double last);
void showMonthly(Appliance list[], int count, double bills[]);
void showDaily(double days[], int count);
// Part B: Abdihamid
double readNumber(const char *prompt, double low, double high);
int readInt(const char *prompt, int low, int high);
void recordAppliances(Appliance list[], int &count);
void recordBill(double bills[]);
void recordDay(double days[], int &count);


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

double readNumber(const char *prompt, double low, double high) {
    double value;
    cout << prompt;
    while (!(cin >> value) || value < low || value > high) {
        if (cin.eof()) return low;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid. Enter a value between " << low << " and " << high << ": ";
    }
    cin.ignore(10000, '\n');   // discard anything left on the line
    return value;
}

int readInt(const char *prompt, int low, int high) {
    int value;
    cout << prompt;
    while (!(cin >> value) || value < low || value > high) {
        if (cin.eof()) return low;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid. Enter a whole number between " << low << " and " << high << ": ";
    }
    cin.ignore(10000, '\n');
    return value;
}

void recordAppliances(Appliance list[], int &count) {
    if (count >= MAX_APP) {
        cout << "Appliance list is full.\n";
        return;
    }
    int howMany = readInt("How many appliances to add? ", 1, MAX_APP - count);

    for (int i = 0; i < howMany; i++) {
        Appliance *a = &list[count];
        cout << "\nAppliance #" << count + 1 << "\nName (one word): ";
        cin >> setw(30) >> a->name;
        cin.ignore(10000, '\n');   // drop extra words so they don't break the next prompt
        a->watts = readNumber("Power in watts (1 - 10000): ", 1, 10000);
        a->hours = readNumber("Hours used per day (0 - 24): ", 0, 24);
        a->peakHours = readNumber("Peak hours per day (0 - hours): ", 0, a->hours);
        count++;
    }
    cout << "Saved! Total appliances: " << count << "\n";
}

void recordBill(double bills[]) {
    int month = readInt("Month (1-12): ", 1, 12);
    bills[month] = readNumber("Bill amount: ", 0, 10000000);
    cout << "Bill saved.\n";
}

void recordDay(double days[], int &count) {
    if (count >= MAX_DAYS) {
        cout << "Daily list is full.\n";
        return;
    }
    days[count] = readNumber("Daily cost: ", 0, 1000000);
    count++;
    cout << "Saved as Day #" << count << ".\n";
}


int main() {
    Appliance appliances[MAX_APP];
    double bills[13];
    double days[MAX_DAYS];
    int appCount = 0, dayCount = 0;

    for (int m = 0; m < 13; m++) bills[m] = -1;

    int choice = 0;
    while (choice != 4 && !cin.eof()) {
        cout << "\n=== ENERGY TRACKER ===\n1) Record\n2) Suggestions\n3) Progress\n4) Exit\n";
        choice = readInt("Choice: ", 1, 4);
        if (cin.eof()) break;

        if (choice == 1) {
            int sub = 0;
            while (sub != 4 && !cin.eof()) {
                cout << "\n-- RECORD --\n1) Monthly bill\n2) Appliances\n3) Daily cost\n4) Back\n";
                sub = readInt("Choice: ", 1, 4);
                if (cin.eof()) break;
                if (sub == 1) recordBill(bills);
                else if (sub == 2) recordAppliances(appliances, appCount);
                else if (sub == 3) recordDay(days, dayCount);
            }
        } else if (choice == 2) {
            showSuggestions(appliances, appCount);
        } else if (choice == 3) {
            int sub = 0;
            while (sub != 3 && !cin.eof()) {
                cout << "\n-- PROGRESS --\n1) Monthly report\n2) Daily report\n3) Back\n";
                sub = readInt("Choice: ", 1, 3);
                if (cin.eof()) break;
                if (sub == 1) showMonthly(appliances, appCount, bills);
                else if (sub == 2) showDaily(days, dayCount);
            }
        }
    }
    cout << "Goodbye!\n";
    return 0;
}