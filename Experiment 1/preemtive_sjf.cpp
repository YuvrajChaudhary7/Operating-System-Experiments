#include <iostream>
#include <iomanip>
using namespace std;

struct Process {
    int id, at, bt, rt, ct, wt, tat;
};

int main() {
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;

        cout << "Enter Arrival Time for P" << i + 1 << ": ";
        cin >> p[i].at;

        cout << "Enter Burst Time for P" << i + 1 << ": ";
        cin >> p[i].bt;

        p[i].rt = p[i].bt;   // Remaining time
    }

    int completed = 0;
    int currentTime = 0;

    float totalWT = 0;
    float totalTAT = 0;

    while (completed < n) {
        int shortest = -1;

        // Find process with shortest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].at <= currentTime && p[i].rt > 0) {

                if (shortest == -1 ||
                    p[i].rt < p[shortest].rt) {
                    shortest = i;
                }
            }
        }

        // If no process has arrived
        if (shortest == -1) {
            currentTime++;
            continue;
        }

        // Execute for 1 unit of time
        p[shortest].rt--;
        currentTime++;

        // Process completed
        if (p[shortest].rt == 0) {
            completed++;

            p[shortest].ct = currentTime;

            p[shortest].tat =
                p[shortest].ct - p[shortest].at;

            p[shortest].wt =
                p[shortest].tat - p[shortest].bt;

            totalWT += p[shortest].wt;
            totalTAT += p[shortest].tat;
        }
    }

    cout << "\nProcess\tAT\tBT\tCT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << p[i].id << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].wt << "\t"
             << p[i].tat << endl;
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;

    return 0;
}