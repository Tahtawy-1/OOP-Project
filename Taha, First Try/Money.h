#pragma once

/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
*/


class Money {
private:
    static const int filsPerDinar = 1000;

    int fils;

public:
    Money(int dinars = 0, int fils = 0);

    // Accessors
    int getFils() const;
    int getDinars() const;
    int getRemainderFils() const;

    bool setFils(int newFils);

    Money add(const Money& other) const;
    Money subtract(const Money& other) const;
    Money multiply(int quantity) const;

    // Named comparisons
    bool equals(const Money& other) const;
    bool lessThan(const Money& other) const;
    bool greaterThan(const Money& other) const;

    void print() const;

    static int getFilsPerDinar();
};
