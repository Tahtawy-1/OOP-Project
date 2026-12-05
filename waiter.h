#ifndef WAITER_H
#define WAITER_H
#include <string>
using namespace std;
/*
    
Zaid Yaseen 20250187
Zaid Smadi 
Taha Amro 
Adi Al-Hourani 
Rawwad almansara 20250192
the default constructor can be called with no arguments so arrays of waiters work
staffNumber is const it never changes

a copy gets a new staff number and the destructor decreases the counnt

creating more waiters make will prin an error message
*/
class waiter
{
    const int staffNumber;
    const string name;
    static int numberWaiters; 
    static int nextStaffNumber;
    static const int maxWaiters;
    public:
        //constructors
        waiter(string n = "");
        waiter(const waiter& other);
        ~waiter();
        //getters
        int getStaffNumber() const;
        string getName() const;
        //static
        static int getnextStaffNumber();
        static int getNumberWaiters();
        static int getMaxWaiters(); 
        //print
        void print() const;

};



#endif
