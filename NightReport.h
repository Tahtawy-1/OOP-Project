#pragma once

#include <iostream>
using namespace std;
#include "Restaurant.h" 


class NightReport {
public:
    int getTablesUsed(const Restaurant& r) const;
    int getGuestsServed(const Restaurant& r) const;
    void printReport(const Restaurant& r) const;
};
