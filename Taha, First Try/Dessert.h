/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#ifndef DININGOUT_DESSERT_H
#define DININGOUT_DESSERT_H

#include "MenuItem.h"
#include "Rating.h"
#include <climits>
#include <iostream>

class Dessert : public MenuItem, public Rating {
private:
    static const int freePortionInterval = 3;
    bool containsNuts;

public:
    Dessert(bool containsNuts = false)
        : Dessert("Unnamed", "", Money(), 0, containsNuts) {}

    Dessert(const char* name, const char* description, const Money& price,
            int portions, bool containsNuts = false)
        : MenuItem(name, description, price, portions), Rating(), containsNuts(containsNuts) {
        std::cout << "[create] Dessert\n";
    }

    Dessert(const Dessert& other)
        : MenuItem(other), Rating(other), containsNuts(other.containsNuts) {
        std::cout << "[create] Dessert\n";
    }

    ~Dessert() { std::cout << "[destroy] Dessert\n"; }

    bool getContainsNuts() const { return containsNuts; }
    void setContainsNuts(bool containsNuts) { this->containsNuts = containsNuts; }

    bool priceForQuantity(int quantity, Money& total) const {
        if (quantity <= 0) return false;
        int paidPortions = quantity - quantity / freePortionInterval;
        int unitFils = getPrice().getFils();
        if (unitFils < 0 || unitFils > INT_MAX / paidPortions) return false;
        return total.setFils(unitFils * paidPortions);
    }

    void print() const {
        MenuItem::print();
        std::cout << " | " << (containsNuts ? "contains nuts" : "no nuts") << '\n';
    }

    static int getFreePortionInterval() { return freePortionInterval; }
};

#endif
