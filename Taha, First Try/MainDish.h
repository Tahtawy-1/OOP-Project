/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#ifndef DININGOUT_MAINDISH_H
#define DININGOUT_MAINDISH_H

#include "MenuItem.h"
#include "Rating.h"
#include <iostream>

class MainDish : public MenuItem, public Rating {
private:
    static const int minSpiceLevel = 0;
    static const int maxSpiceLevel = 3;
    int spiceLevel;
    int preparationTimeMinutes;

public:
    MainDish(int spiceLevel = 0, int preparationTimeMinutes = 0)
        : MainDish("Unnamed", "", Money(), 0, spiceLevel, preparationTimeMinutes) {}

    MainDish(const char* name, const char* description, const Money& price,
             int portions, int spiceLevel = 0, int preparationTimeMinutes = 0)
        : MenuItem(name, description, price, portions), Rating(),
          spiceLevel(0), preparationTimeMinutes(0) {
        setSpiceLevel(spiceLevel);
        setPreparationTimeMinutes(preparationTimeMinutes);
        std::cout << "[create] MainDish\n";
    }

    MainDish(const MainDish& other)
        : MenuItem(other), Rating(other), spiceLevel(other.spiceLevel),
          preparationTimeMinutes(other.preparationTimeMinutes) {
        std::cout << "[create] MainDish\n";
    }

    ~MainDish() { std::cout << "[destroy] MainDish\n"; }

    int getSpiceLevel() const { return spiceLevel; }
    int getPreparationTimeMinutes() const { return preparationTimeMinutes; }

    bool setSpiceLevel(int spiceLevel) {
        if (spiceLevel < minSpiceLevel || spiceLevel > maxSpiceLevel) return false;
        this->spiceLevel = spiceLevel;
        return true;
    }

    bool setPreparationTimeMinutes(int preparationTimeMinutes) {
        if (preparationTimeMinutes < 0) return false;
        this->preparationTimeMinutes = preparationTimeMinutes;
        return true;
    }

    void print() const {
        MenuItem::print();
        std::cout << " | spice " << spiceLevel << "/3 | prep "
                  << preparationTimeMinutes << " min\n";
    }

    static int getMinSpiceLevel() { return minSpiceLevel; }
    static int getMaxSpiceLevel() { return maxSpiceLevel; }
};

#endif
