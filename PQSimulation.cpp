#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include "PQType.h"
#include "Customer.h"
using namespace std;

int main() {
    ifstream inFile("roster.txt");
    ofstream outFile("pq_wait_times.txt");

    if (!inFile) {
        cerr << "Error opening roster.txt, Please Try Again.\n";
        return 1;
    }

    vector<pair<string, string>> roster;
    string first, last;

    while (inFile >> first >> last) {
        roster.emplace_back(first, last);
    }

    PQType<Customer> queue(500);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, roster.size() - 1);
    uniform_real_distribution<> prob(0.0, 1.0);

    int currentCount = 0;

    for (int i = 0; i < 10; ++i) {
        auto& name = roster[dist(gen)];//auto is template for var
        queue.Enqueue(Customer(name.first, name.second, ++currentCount));
    }

    vector<pair<string, int>> servedCustomers;

    int served = 0;

    while (served < 200) {
        double p = prob(gen);

        try {
            if (p < 0.6) 
            { // Enqueue
                auto& name = roster[dist(gen)];
                queue.Enqueue(Customer(name.first, name.second, ++currentCount));
            } else 
            { // Dequeue
                Customer c;
                queue.Dequeue(c);

                int waitTime = currentCount - c.arrivalNumber;
                servedCustomers.emplace_back(c.getFullName(), waitTime);

                served++;
            }
        }
        catch (...) {
            cout << "Queue is empty, cannot dequeue.\n";
            return 1;
        }
    }

    // Output
    outFile << "Customer Wait Times:\n";
    for (const auto& entry : servedCustomers) {
        outFile << entry.first << " - Wait Time: " << entry.second << "\n";
    }

    // Sort by time wasted
    sort(servedCustomers.begin(), servedCustomers.end(), [](const auto& a, const auto& b) {
            return a.second < b.second;
        });

    outFile << "\nSorted by Wait Time:\n";
    for (const auto& entry : servedCustomers) {
        outFile << entry.first << " - Wait time: " << entry.second << "\n";
    }

    cout << "Simulation complete. Output written to pq_wait_times.txt\n";

    return 0;
}