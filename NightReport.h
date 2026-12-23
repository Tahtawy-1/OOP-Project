#pragma once
#include <iostream>
using namespace std;
#include "Restaurant.h"

class NightReport {
public:
    NightReport() {cout << "[crate] night report" << endl;}
    ~NightReport() {cout << "[destroy] night report" << endl;}

    int getTablesUsed(const Restaurant& r) const
    {
        int count = 0;
        for(int i=0; i<20; i++)
        {
            if(r.tables[i].wasUsed())
                count++;
        }
        return count;
    }

    int getGuestsServed(const Restaurant& r) const
    {
        int total = 0;
        for(int i=0; i<20; i++)
        {
            if(r.tables[i].wasUsed())
                total = total + r.tables[i].getGuestsServed();
        }
        return total;
    }

    void printReport(const Restaurant& r) const
    {
        for(int i=0; i<20; i++)
        {
            if(r.tables[i].wasUsed())
            {
                cout << "table " << r.tables[i].getNumber() << " used: ";
                cout << r.tables[i].getGuestsServed() << " guests " << endl;
            }
        }
        cout << "tables_used: " << getTablesUsed(r) << endl;
        cout << "guests served: " << getGuestsServed(r) << endl;
    }
};
