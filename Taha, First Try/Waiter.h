/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#pragma once
#include <iostream>
#include <string>
#include "Rating.h"
using namespace std;

class Waiter : public Rating
{
    const int staffNumber;
    const string name;
    static int numberWaiters;
    static int nextStaffNumber;
public:
    Waiter(string n = "") : staffNumber(nextStaffNumber), name(n)
    {
        nextStaffNumber++;
        numberWaiters++;
        cout << "[creat] waitr #" << staffNumber << endl;
    }

    Waiter(const Waiter& other) : Rating(other),staffNumber(nextStaffNumber), name(other.name)
    {
        nextStaffNumber++;
        numberWaiters++;
        cout << "[create] waiter #" << staffNumber << endl;
    }

    ~Waiter()
    {
        numberWaiters--;
        cout << "[destroy] waiiter #" << staffNumber << endl;
    }

    int getStaffNumber() const 
        {
            return staffNumber;
        }
    string getName() const 
        {
            return name;
        }
    static int getnextStaffNumber() 
        {
            return nextStaffNumber;
        }

    void print() const
    {
        cout << "waiter #" << staffNumber << " " << name << ": ";
        printRating();
    }
};

int Waiter::numberWaiters= 0;
int Waiter::nextStaffNumber = 17;
