/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#ifndef DININGOUT_DRINK_H
#define DININGOUT_DRINK_H

#include "MenuItem.h"
#include <climits>
#include <iostream>

class Drink : public MenuItem {
public:
    enum CupSize { small, medium, large };

private:
    static const int largeSurchargeFils = 500;
    CupSize cupSize;
    bool hot;

public:
    Drink(CupSize cupSize = medium, bool hot = false)
        : Drink("Unnamed", "", Money(), 0, cupSize, hot) {}

    Drink(const char* name, const char* description, const Money& price,
          int portions, CupSize cupSize = medium, bool hot = false)
        : MenuItem(name, description, price, portions), cupSize(medium), hot(hot) {
        setCupSize(cupSize);
        std::cout << "[create] Drink\n";
    }

    Drink(const Drink& other)
        : MenuItem(other), cupSize(other.cupSize), hot(other.hot) {
        std::cout << "[create] Drink\n";
    }

    ~Drink() { std::cout << "[destroy] Drink\n"; }

    CupSize getCupSize() const { return cupSize; }
    bool isHot() const { return hot; }

    bool setCupSize(CupSize cupSize) {
        if (cupSize != small && cupSize != medium && cupSize != large) return false;
        this->cupSize = cupSize;
        return true;
    }

    void setHot(bool hot) { this->hot = hot; }

    bool priceForQuantity(int quantity, Money& total) const {
        if (quantity <= 0) return false;
        int unitFils = getPrice().getFils();
        if (unitFils < 0) return false;
        if (cupSize == large) {
            if (unitFils > INT_MAX - largeSurchargeFils) return false;
            unitFils += largeSurchargeFils;
        }
        if (unitFils > INT_MAX / quantity) return false;
        return total.setFils(unitFils * quantity);
    }

    void print() const {
        MenuItem::print();
        std::cout << " | " << (cupSize == small ? "small" : cupSize == medium ? "medium" : "large")
                  << ", " << (hot ? "hot" : "cold") << '\n';
    }

    static int getLargeSurchargeFils() { return largeSurchargeFils; }
};

#endif
