#include <iostream>
#include <iomanip>
using namespace std;

struct Process {
    int id;
    int at;  // Arrival Time
    int bt;  // Burst Time
    int ct;  // Completion Time
    int wt;  // Waiting Time
    int tat; // Turnaround Time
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
    }

    int completed = 0;
    int currentTime = 0;
    float totalWT = 0, totalTAT = 0;

    bool done[n] = {false};

    while (completed < n) {
        int shortest = -1;

        // Find shortest job among arrived processes
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= currentTime) {
                if (shortest == -1 ||
                    p[i].bt < p[shortest].bt) {
                    shortest = i;
                }
            }
        }

        // If no process has arrived, move time forward
        if (shortest == -1) {
            currentTime++;
            continue;
        }

        // Execute selected process
        currentTime += p[shortest].bt;

        p[shortest].ct = currentTime;
        p[shortest].tat = p[shortest].ct - p[shortest].at;
        p[shortest].wt = p[shortest].tat - p[shortest].bt;

        totalWT += p[shortest].wt;
        totalTAT += p[shortest].tat;

        done[shortest] = true;
        completed++;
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