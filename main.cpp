#include <iostream>
using namespace std;

struct Appliance {
    char name[30];
    float watts, hours, peakHours;
};

const float NORMAL = 40, PEAK = 50;

float cost(const Appliance *a);

const float GOAL = 0.5;

struct Plan {
    float newHours;
    float newPeakHours;
    float newCost;
};

void makePlan(const Appliance *a, Plan *p) {
    float kw = a->watts / 1000;
    float current = cost(a);
    float target = current * (1 - GOAL);
    float needed = current - target;
    float peakSaving = kw * a->peakHours * (PEAK - NORMAL);

    if (current <= 0) {
        p->newHours = a->hours;
        p->newPeakHours = a->peakHours;
    } else if (peakSaving >= needed) {
        p->newHours = a->hours;
        p->newPeakHours = a->peakHours - needed / (kw * (PEAK - NORMAL));
    } else {
        p->newPeakHours = 0;
        p->newHours = target / (kw * NORMAL);
    }

    p->newCost = kw * (p->newHours * NORMAL + p->newPeakHours * (PEAK - NORMAL));
}

void showSavingsPlan(const Appliance *list, int n) {
    Plan plans[10];
    float before = 0, after = 0;

    cout << "\n--- Plan to Cut the Daily Cost by 50% ---\n";

    for (int i = 0; i < n; i++) {
        const Appliance *a = &list[i];
        makePlan(a, &plans[i]);

        cout << a->name << ":\n";
        cout << "  Peak hours: " << a->peakHours << " -> " << plans[i].newPeakHours << "\n";
        cout << "  Usage hours: " << a->hours << " -> " << plans[i].newHours << " per day\n";
        cout << "  Cost: Rs " << cost(a) << " -> Rs " << plans[i].newCost << "\n";

        before += cost(a);
        after += plans[i].newCost;
    }

    cout << "Total cost per day: Rs " << before << " -> Rs " << after << "\n";

    if (before > 0)
        cout << "Saving: Rs " << before - after << " (" << (before - after) / before * 100 << "%)\n";
    else
        cout << "Nothing to save, the cost is already zero.\n";
}