#pragma once
/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894

*/

#include <string>
using namespace std;

class Waiter
{
    const int staffNumber;
    const string name;
    static int numberWaiters;
    static int nextStaffNumber;
public:
    // Constructors
    Waiter(string n = "");
    Waiter(const Waiter& other);
    ~Waiter();

    // Getters
    int getStaffNumber() const;
    string getName() const;
    static int getnextStaffNumber();

    // Print
    void print() const;
};
