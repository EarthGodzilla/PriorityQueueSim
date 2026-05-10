#pragma once
#include <string>
using namespace std;

class Customer {
public:
    string firstName, lastName;
    int arrivalNumber{}, priority{};

    Customer() = default;

    Customer(string f, string l, int num):firstName(move(f)), lastName(move(l)), arrivalNumber(num)
    {
        priority = firstName.length() + lastName.length();
    }

    string getFullName() const {
        return firstName + " " + lastName;
    }

    // priority based
    bool operator<(const Customer& other) const {
        return priority < other.priority;
    }

    bool operator>(const Customer& other) const {
        return priority > other.priority;
    }

    bool operator<=(const Customer& other) const {
        return priority <= other.priority;
    }

    bool operator>=(const Customer& other) const {
        return priority >= other.priority;
    }

    bool operator==(const Customer& other) const {
        return priority == other.priority;
    }
};