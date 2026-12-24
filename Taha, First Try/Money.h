#ifndef DININGOUT_MONEY_H
#define DININGOUT_MONEY_H

/*
Zaid Smadi 20250151
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al-Hourani 20250315
*/

#include <iostream>

class Money {
private:
    static const int filsPerDinar = 1000;

    int fils;

public:
    Money(int dinars = 0, int extraFils = 0) {
        fils = dinars * filsPerDinar + extraFils;
    }

    int getFils() const {
        return fils;
    }

    int getDinars() const {
        return fils / filsPerDinar;
    }

    int getRemainderFils() const {
        return fils % filsPerDinar;
    }

    bool setFils(int newFils) {
        if (newFils < 0) {
            return false;
        }
        fils = newFils;
        return true;
    }

    Money add(const Money& other) const {
        return Money(0, fils + other.fils);
    }

    Money subtract(const Money& other) const {
        return Money(0, fils - other.fils);
    }

    Money multiply(int quantity) const {
        return Money(0, fils * quantity);
    }

    Money divide(int parts) const {
        if (parts <= 0) {
            return *this;
        }
        return Money(0, fils / parts);
    }

    bool equals(const Money& other) const {
        return fils == other.fils;
    }

    bool lessThan(const Money& other) const {
        return fils < other.fils;
    }

    bool greaterThan(const Money& other) const {
        return fils > other.fils;
    }

    void print() const {
        int amount = fils;
        if (amount < 0) {
            std::cout << "-";
            amount = -amount;
        }
        int remainder = amount % filsPerDinar;
        std::cout << amount / filsPerDinar << ".";
        if (remainder < 100) {
            std::cout << "0";
        }
        if (remainder < 10) {
            std::cout << "0";
        }
        std::cout << remainder << " JD";
    }

    static int getFilsPerDinar() {
        return filsPerDinar;
    }
};

#endif
