#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

const int MAX_APPLIANCES = 50;
const int MAX_MONTHS = 12;
const int MAX_DAILY = 365;
const double NORMAL_RATE = 40.0; // cost per kWh during normal hours
const double PEAK_RATE = 50.0;   // cost per kWh during peak hours

struct Appliance {
    char name[30];
    double watts;
    double hours;
    double peakHours;
};

struct MonthlyBill {
    int month;      // 1 to 12
    double amount;  // bill amount
};

struct DailyEntry {
    int dayNumber;  // sequential day index
    double cost;    // recorded daily cost
};

// Reads a numeric value within [low, high] using a while loop
double readNumber(const char *prompt, double low, double high) {
    double value;
    cout << prompt;
    while (!(cin >> value) || value < low || value > high) {
        if (cin.eof()) return low;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter a value between " << low << " and " << high << ": ";
    }
    return value;
}

// Calculates daily kWh for a single appliance via pointer
double dailyUnits(const Appliance *app) {
    return (app->watts * app->hours) / 1000.0;
}

// Calculates daily cost for a single appliance via pointer
double dailyCost(const Appliance *app) {
    double totalUnits = dailyUnits(app);
    double peakUnits = (app->watts * app->peakHours) / 1000.0;
    double normalUnits = totalUnits - peakUnits;
    if (normalUnits < 0.0) normalUnits = 0.0;
    return (normalUnits * NORMAL_RATE) + (peakUnits * PEAK_RATE);
}

// Records new appliances and appends them to the existing array
void recordAppliances(Appliance *list, int &count) {
    if (count >= MAX_APPLIANCES) {
        cout << "Appliance capacity reached (" << MAX_APPLIANCES << ").\n";
        return;
    }
    int available = MAX_APPLIANCES - count;
    int addCount = (int)readNumber("How many appliances do you want to add? ", 1, available);

    // for loop runs until addCount new appliances are recorded
    for (int i = 0; i < addCount; i++) {
        Appliance *current = &list[count];
        cout << "\n--- Appliance #" << (count + 1) << " ---\n";
        cout << "Name (one word, max 29 chars): ";
        cin >> setw(30) >> current->name;
        cin.ignore(10000, '\n');

        current->watts = readNumber("Power in watts (1 - 10000): ", 1.0, 10000.0);
        current->hours = readNumber("Hours used per day (0 - 24): ", 0.0, 24.0);
        current->peakHours = readNumber("Peak hours used per day (0 - hours): ", 0.0, current->hours);
        count++;
    }
    cout << "\nRecorded! Total appliances in memory: " << count << "\n";
}

// Records or updates a monthly bill (1-12)
void recordMonthlyBill(MonthlyBill *bills, int &billCount) {
    int month = (int)readNumber("Enter month (1-12): ", 1.0, 12.0);
    double amount = readNumber("Enter bill amount for this month: ", 0.0, 10000000.0);

    // Check if month already exists so we update instead of duplicating
    for (int i = 0; i < billCount; i++) {
        if ((bills + i)->month == month) {
            (bills + i)->amount = amount;
            cout << "Updated existing record for month " << month << ".\n";
            return;
        }
    }

    if (billCount < MAX_MONTHS) {
        (bills + billCount)->month = month;
        (bills + billCount)->amount = amount;
        billCount++;
        cout << "Monthly bill saved.\n";
    } else {
        cout << "Monthly bill storage full.\n";
    }
}

// Records a daily cost entry
void recordDailyCost(DailyEntry *days, int &dayCount) {
    if (dayCount >= MAX_DAILY) {
        cout << "Daily record limit reached.\n";
        return;
    }
    double cost = readNumber("Enter daily energy cost: ", 0.0, 1000000.0);
    days[dayCount].dayNumber = dayCount + 1;
    days[dayCount].cost = cost;
    dayCount++;
    cout << "Daily cost saved as Day #" << dayCount << ".\n";
}

// Handles Record sub-menu
void handleRecordMenu(Appliance *appliances, int &appCount,
                       MonthlyBill *bills, int &billCount,
                       DailyEntry *days, int &dayCount) {
    int choice;
    do {
        cout << "\n--- RECORD MENU ---\n";
        cout << "1) Enter monthly past bills (1-12)\n";
        cout << "2) Record appliances\n";
        cout << "3) Record daily cost\n";
        cout << "4) Back to main menu\n";
        choice = (int)readNumber("Choose an option (1-4): ", 1.0, 4.0);

        switch (choice) {
            case 1:
                recordMonthlyBill(bills, billCount);
                break;
            case 2:
                recordAppliances(appliances, appCount);
                break;
            case 3:
                recordDailyCost(days, dayCount);
                break;
            case 4:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid selection.\n";
        }
    } while (choice != 4);
}

// Suggests adjusted total hours and peak hours per appliance to cut cost by targetPct%
void showSuggestions(const Appliance *appliances, int appCount) {
    if (appCount == 0) {
        cout << "\nNo appliances recorded yet. Please record appliances first.\n";
        return;
    }

    cout << "\n--- COST REDUCTION SUGGESTIONS ---\n";
    cout << "1) Cut down cost by 20%\n";
    cout << "2) Cut down cost by 40%\n";
    cout << "3) Cut down cost by 50%\n";
    int option = (int)readNumber("Select target reduction (1-3): ", 1.0, 3.0);

    double reduction = 0.0;
    if (option == 1) {
        reduction = 0.20;
    } else if (option == 2) {
        reduction = 0.40;
    } else {
        reduction = 0.50;
    }

    double keepFactor = 1.0 - reduction;
    cout << fixed << setprecision(2);
    cout << "\nTarget: " << (reduction * 100.0) << "% cost reduction\n";

    for (int i = 0; i < appCount; i++) {
        const Appliance *app = appliances + i;
        double currentCost = dailyCost(app);
        double targetCost = currentCost * keepFactor;

        // First shift peak hours down toward targetCost at PEAK_RATE
        double maxPeakCost = app->peakHours * (app->watts / 1000.0) * PEAK_RATE;
        double newPeakHours = 0.0;
        double remainingCost = 0.0;

        if (targetCost <= maxPeakCost) {
            double kW = app->watts / 1000.0;
            newPeakHours = (kW > 0.0) ? (targetCost / (kW * PEAK_RATE)) : 0.0;
            remainingCost = 0.0;
        } else {
            newPeakHours = app->peakHours;
            remainingCost = targetCost - maxPeakCost;
        }

        // Convert any remaining target cost into normal-rate hours
        double kW = app->watts / 1000.0;
        double extraNormalHours = (kW > 0.0) ? (remainingCost / (kW * NORMAL_RATE)) : 0.0;
        double newTotalHours = newPeakHours + extraNormalHours;

        if (newPeakHours > newTotalHours) {
            newPeakHours = newTotalHours;
        }

        cout << "- " << app->name
             << " | Current Cost: " << currentCost
             << " -> Target Cost: " << targetCost
             << " | Suggested Total Hours: " << newTotalHours << " hrs"
             << " (Peak Hours: " << newPeakHours << " hrs)\n";
    }
}

// Displays monthly appliance breakdown, overall cost, and numerical progress score
void showMonthlyProgress(const Appliance *appliances, int appCount,
                       const MonthlyBill *bills, int billCount) {
    if (appCount == 0 && billCount == 0) {
        cout << "\nNo appliance or monthly bill records available yet.\n";
        return;
    }

    double totalMonthlyAppCost = 0.0;
    cout << fixed << setprecision(2);

    if (appCount > 0) {
        cout << "\n--- ESTIMATED MONTHLY APPLIANCE COST (30 DAYS) ---\n";
        for (int i = 0; i < appCount; i++) {
            const Appliance *app = appliances + i;
            double appMonthlyCost = dailyCost(app) * 30.0;
            totalMonthlyAppCost += appMonthlyCost;
            cout << app->name << ": " << appMonthlyCost << " / month\n";
        }
        cout << "Total Estimated Monthly Appliance Cost: " << totalMonthlyAppCost << "\n";
    }

    if (billCount == 0) {
        cout << "No past monthly bills recorded yet to compare month-over-month progress.\n";
        return;
    }

    // Sort bills by month (1..12) using a simple swap loop for clear trend analysis
    MonthlyBill sorted[MAX_MONTHS];
    for (int i = 0; i < billCount; i++) sorted[i] = bills[i];
    for (int i = 0; i < billCount - 1; i++) {
        for (int j = i + 1; j < billCount; j++) {
            if (sorted[j].month < sorted[i].month) {
                MonthlyBill temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

    double overallBills = 0.0;
    cout << "\n--- RECORDED MONTHLY BILLS ---\n";
    for (int i = 0; i < billCount; i++) {
        cout << "Month " << sorted[i].month << ": " << sorted[i].amount << "\n";
        overallBills += sorted[i].amount;
    }
    cout << "Overall Recorded Monthly Bills Total: " << overallBills << "\n";

    if (billCount >= 2) {
        double firstBill = sorted[0].amount;
        double latestBill = sorted[billCount - 1].amount;
        // Numerical progress score: positive means spending decreased (good), negative means increased
        double progressScore = (firstBill > 0.0)
            ? ((firstBill - latestBill) / firstBill) * 100.0
            : 0.0;

        cout << "Progress Score (Month " << sorted[0].month
             << " to Month " << sorted[billCount - 1].month << "): "
             << progressScore << "\n";

        if (progressScore > 0.0) {
            cout << "Status: PROGRESSING (bill decreased from " << firstBill << " to " << latestBill << ").\n";
        } else if (progressScore < 0.0) {
            cout << "Status: NOT PROGRESSING (bill increased from " << firstBill << " to " << latestBill << ").\n";
        } else {
            cout << "Status: FLAT / UNCHANGED.\n";
        }
    } else {
        cout << "Record at least 2 months of bills to calculate a month-over-month progress score.\n";
    }
}

// Displays daily cost history and numerical progress score
void showDailyProgress(const DailyEntry *days, int dayCount) {
    if (dayCount == 0) {
        cout << "\nNo daily cost entries recorded yet.\n";
        return;
    }

    double totalDailyCost = 0.0;
    cout << fixed << setprecision(2);
    cout << "\n--- DAILY PROGRESS REPORT ---\n";
    int idx = 0;
    while (idx < dayCount) {
        cout << "Day #" << days[idx].dayNumber << ": " << days[idx].cost << "\n";
        totalDailyCost += days[idx].cost;
        idx++;
    }
    cout << "Overall Recorded Daily Cost Total: " << totalDailyCost << "\n";

    if (dayCount >= 2) {
        double firstDay = days[0].cost;
        double lastDay = days[dayCount - 1].cost;
        // Numerical progress score: positive when latest daily cost is lower than the first recorded day
        double dailyScore = (firstDay > 0.0)
            ? ((firstDay - lastDay) / firstDay) * 100.0
            : 0.0;

        cout << "Daily Progress Score: " << dailyScore << "\n";
        if (dailyScore > 0.0) {
            cout << "Status: PROGRESSING (daily cost dropped from " << firstDay << " to " << lastDay << ").\n";
        } else if (dailyScore < 0.0) {
            cout << "Status: NOT PROGRESSING (daily cost rose from " << firstDay << " to " << lastDay << ").\n";
        } else {
            cout << "Status: UNCHANGED.\n";
        }
    } else {
        cout << "Record at least 2 days of costs to compute a daily progress score.\n";
    }
}

// Handles Progress sub-menu
void handleProgressMenu(const Appliance *appliances, int appCount,
                        const MonthlyBill *bills, int billCount,
                        const DailyEntry *days, int dayCount) {
    int choice;
    do {
        cout << "\n--- PROGRESS MENU ---\n";
        cout << "1) Monthly progress report (appliances, bills & overall cost)\n";
        cout << "2) Daily progress report\n";
        cout << "3) Back to main menu\n";
        choice = (int)readNumber("Choose an option (1-3): ", 1.0, 3.0);

        switch (choice) {
            case 1:
                showMonthlyProgress(appliances, appCount, bills, billCount);
                break;
            case 2:
                showDailyProgress(days, dayCount);
                break;
            case 3:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid selection.\n";
        }
    } while (choice != 3);
}

int main() {
    Appliance appliances[MAX_APPLIANCES];
    MonthlyBill bills[MAX_MONTHS];
    DailyEntry days[MAX_DAILY];

    int appCount = 0;
    int billCount = 0;
    int dayCount = 0;

    int mainChoice = 0;
    while (mainChoice != 4) {
        cout << "\n=== ENERGY TRACKER ===\n";
        cout << "1) Record\n";
        cout << "2) Suggestions\n";
        cout << "3) Progress\n";
        cout << "4) Exit\n";
        mainChoice = (int)readNumber("Enter choice (1-4): ", 1.0, 4.0);

        if (mainChoice == 1) {
            handleRecordMenu(appliances, appCount, bills, billCount, days, dayCount);
        } else if (mainChoice == 2) {
            showSuggestions(appliances, appCount);
        } else if (mainChoice == 3) {
            handleProgressMenu(appliances, appCount, bills, billCount, days, dayCount);
        } else if (mainChoice == 4) {
            cout << "Exiting Energy Tracker. Goodbye!\n";
        }
    }

    return 0;
}
