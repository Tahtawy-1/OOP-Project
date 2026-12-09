#ifndef DININGOUT_PAYING_H
#define DININGOUT_PAYING_H

#include "Money.h"

class MenuItem;

bool addTip(Money& bill, int tipPercent = 0);

bool splitBill(const Money& bill, int payers, int groupSize, Money shares[], int maxShares);

bool printReceipt(const MenuItem& item, int quantity);

#endif
