
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {

    int cap, process, nsec;
    int count = 0, drop = 0, sent;

    // Get bucket capacity
    cout << "Enter the bucket size:\n";
    cin >> cap;

    // Get processing rate
    cout << "Enter the processing rate:\n";
    cin >> process;

    // Get simulation duration
    cout << "Enter the number of seconds:\n";
    cin >> nsec;

    if (process <= 0 || cap < 0 || nsec < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    // Store incoming packets for each second
    vector<int> inp(nsec);

    for (int i = 0; i < nsec; i++) {
        cout << "Enter the packet size entering at "
             << i + 1 << " sec:\n";

        cin >> inp[i];
    }

    cout << "\nSecond | Received | Sent | Remaining | Dropped\n";
    cout << "------------------------------------------------\n";

    int i;

    // Process incoming packets
    for (i = 0; i < nsec; i++) {

        // Add incoming packets to bucket
        count += inp[i];

        // Check for overflow
        if (count > cap) {
            drop = count - cap;
            count = cap;
        }

        // Send packets at fixed processing rate
        sent = min(count, process);

        // Remove sent packets from bucket
        count -= sent;

        // Display current status
        cout << i + 1 << "\t "
             << inp[i] << "\t  "
             << sent << "\t  "
             << count << "\t\t "
             << drop << "\n";

        // Reset dropped packets for next second
        drop = 0;
    }

    // Empty the remaining bucket after input ends
    for (; count != 0; i++) {

        sent = min(count, process);
        count -= sent;

        cout << i + 1 << "\t "
             << 0 << "\t  "
             << sent << "\t  "
             << count << "\t\t "
             << 0 << "\n";
    }

    return 0;
}
