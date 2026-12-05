#pragma once


/*

Zaid Yaseen 20250187
Zaid Smadi 
Taha Amro
Adi Al-Hourani
Rawwad almansara 20250192
there's no constructor because the class has no variables.

restaurant declares NightReport as a friend so it can read the restaurant s private tables without making them public.
*/

#include <iostream>
using namespace std;
#include "Restaurant.h" 


class NightReport {
public:
    int getTablesUsed(const Restaurant& r) const;
    int getGuestsServed(const Restaurant& r) const;
    void printReport(const Restaurant& r) const;
};
