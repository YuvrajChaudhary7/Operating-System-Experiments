#include <iostream>
#include <cstdlib>
#include <climits>
using namespace std;
int main() {
    int request[100], n, head, i, j;
    bool visited[100] = {false};
    int total = 0, current, closest, minDist, distance;
    cout << "Enter number of requests: ";
    cin >> n;
    if (n <= 0 || n > 100) {
        cout << "Invalid number of requests." << endl;
        return 1;
    }
    cout << "Enter request queue: ";
    for (i = 0; i < n; i++)
        cin >> request[i];
 
    cout << "Enter initial head position: ";
    cin >> head;
 
    current = head;
    cout << "\nSeek sequence: " << head;
 
    for (i = 0; i < n; i++) {
        closest = -1;
        minDist = INT_MAX;
 
        // Find the nearest pending request
        for (j = 0; j < n; j++) {
            if (!visited[j]) {
                distance = abs(request[j] - current);
                if (distance < minDist) {
                    minDist = distance;
                    closest = j;
                }
            }
        }
 
        visited[closest] = true;
        total += minDist;
        current = request[closest];
        cout << " -> " << current;
    }
 
    cout << "\n\nTotal head movement = " << total << " cylinders" << endl;
    return 0;
}