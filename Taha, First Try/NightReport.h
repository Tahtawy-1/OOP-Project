#pragma once

/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894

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
