#pragma once
#include "Money.h"
/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894


*/

/*
Free functions for paying. No classes are declared here.
Failure rule (all functions): return false and leave every argument unchanged
when input is invalid or the output space is too small. Return true on success.
*/

class MenuItem
{
	// Adds a tip to the bill, in place.
	// tipPercent: whole number, 0 to 100 (default 0 = no tip).
	// The tip is calculated as bill * tipPercent / 100, rounded DOWN to whole fils.
	// Returns false (bill unchanged) if tipPercent is outside 0..100.
	bool addTip(Money& bill, int tipPercent = 0);

	// Splits the final bill into equal shares for a group that pays together.
	// bill:      final bill including tip; read only.
	// payers:    number of people paying, 1 to groupSize.
	// groupSize: number of people in the group, must be positive.
	// shares:    caller-owned array; the function writes payers entries
	//            into shares[0] .. shares[payers - 1].
	// maxShares: number of entries that shares can hold.
	// Leftover fils are spread one fil at a time over the first shares, so all
	// shares differ by at most 1 fil and sum exactly to the bill.
	// Returns false (shares untouched) if shares is null, payers is outside
	// 1..groupSize, groupSize is not positive, or maxShares < payers.
	bool splitBill(const Money& bill, int payers, int groupSize, Money shares[], int maxShares);

	// Prints one line of the receipt: the item's name, quantity and line total.
	// The line total is the item's unit price multiplied by quantity.
	// Returns false (nothing printed) if quantity is not positive.
	bool printReceipt(const MenuItem& item, int quantity);
};



