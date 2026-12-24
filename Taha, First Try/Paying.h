#ifndef DININGOUT_PAYING_H
#define DININGOUT_PAYING_H

/*
Zaid Smadi 20250151
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al-Hourani 20250315
*/

#include <iostream>
#include "Money.h"
#include "MenuItem.h"

inline bool addTip(Money& bill, int tipPercent = 0) {
    if (tipPercent < 0) {
        return false;
    }
    int tipFils = bill.getFils() * tipPercent / 100;
    return bill.setFils(bill.getFils() + tipFils);
}

inline bool splitBill(const Money& bill, int payers, int groupSize, Money shares[], int maxShares) {
    if (shares == nullptr || bill.getFils() < 0 || groupSize < 1
        || payers < 1 || payers > groupSize || payers > maxShares) {
        return false;
    }

    int baseShare = bill.getFils() / payers;
    int leftover = bill.getFils() % payers;

    // the first payers each take one of the leftover fils
    for (int i = 0; i < payers; i++) {
        if (i < leftover) {
            shares[i].setFils(baseShare + 1);
        } else {
            shares[i].setFils(baseShare);
        }
    }
    return true;
}

inline bool printReceipt(const MenuItem& item, int quantity) {
    if (quantity < 1) {
        return false;
    }
    Money lineTotal;
    if (!item.priceForQuantity(quantity, lineTotal)) {
        return false;
    }
    std::cout << quantity << " x " << item.getName() << " = ";
    lineTotal.print();
    std::cout << "\n";
    return true;
}

#endif
