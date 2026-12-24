/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#include <iostream>
#include <string>
#include "Dessert.h"
#include "Drink.h"
#include "MainDish.h"
#include "Menu.h"
#include "MenuItem.h"
#include "Money.h"
#include "NightReport.h"
#include "Paying.h"
#include "Rating.h"
#include "Restaurant.h"
#include "Table.h"
#include "Waiter.h"

using namespace std;

int main()
{
	// -------------------------------- Step 1
	cout << "1. Inspect the static item counters" << endl;

	cout << "The number of items in the menu: " << MenuItem::getLiveItemCount() << endl;

	cout << "The ID number of the first Menu Item to be created: " << MenuItem::getNextCode() << endl;

	// -------------------------------- Step 2
	cout << "2. Use Money" << endl;

	Money a(2, 500); // 2.50 JOD
	Money b(1, 250); // 1.25 JOD

	a.add(b).print(); cout << endl;
	a.subtract(b).print(); cout << endl;
	a.multiply(3).print(); cout << endl;
	a.divide(3).print(); cout << endl;
	
	if (b.lessThan(a)) { cout << "Yes" << endl; }
	else { cout << "No" << endl; }

	Money oneDinar(1, 0);
	
	Money shares[3];

	bool splitStat = splitBill(oneDinar, 3, 3, shares, 3);
	
	int totalSplit = 0;

	if (splitStat)
	{
		for (int i = 0; i < 3; i++)
		{
			cout << "Share number " << i + 1 << " pays: " << shares[i].getFils() << " Fils." << endl;
			totalSplit += shares[i].getFils();
		}
		cout << "Total split over 3: " << totalSplit << endl;
	}
	else
	{
		cout << "Split operation failed!" << endl;
	}

	// -------------------------------- Step 3
	
	cout << "3. Open the restaurant" << endl;

	int menuCapacity;
	cout << "Enter the menu capacity (1-50): ";
	cin >> menuCapacity;

	while (!Menu::isValidCapacity(menuCapacity))
	{
		cout << "Invalid menu capacity! try again :";
		cin >> menuCapacity;
	}

	// Starting inner {}
	{
		MainDish mansaf("Mansaf", "Lamb, rice and jameed", Money(9, 500), 12, 1, 25);
		Drink mintTea("Mint tea", "Fresh mint", Money(1, 500), 8, Drink::large, true);
		Dessert baklava("Baklava", "Layered pastry", Money(2, 0), 9, true);
		MenuItem bread;
		
		Restaurant restaurant(menuCapacity);
		restaurant.openRestaurant();

		// -------------------------------- Step 4
		cout << "4. Set up a menu item" << endl;

		bread.setName("taboon bread").setPrice(Money(0, 750)).setPortions(4).setDescription("Warm flatbread");

		cout << "1. Bread portions: " << bread.getPortions() << endl;
		bread.addPortions();
		cout << "2. Bread portions: " << bread.getPortions() << endl;
		bread.addPortions(3);
		cout << "3. Bread portions: " << bread.getPortions() << endl;

		bread.setPrice(Money(-1, 0));
		cout << "Prove that bread price didn't change: " << endl;
		bread.getPrice().print(); cout << endl;

		// -------------------------------- Step 5
		cout << "5. Copy an item and change the original" << endl;
		{
			MenuItem breadCopy(bread);
			bread.setDescription("Warm flatbread served sliced");
			cout << "Original bread code: " << bread.getCode() << endl;
			cout << "Copy bread code: " << breadCopy.getCode() << endl;
			cout << "Original bread describtion: " << bread.getDescription() << endl;
			cout << "Copy bread describtion: " << breadCopy.getDescription() << endl;
		}
		cout << "The number of live menu items: " << MenuItem::getLiveItemCount() << endl;
		
		cout << "Original bread code: " << bread.getCode() << endl;
		cout << "Original bread name: " << bread.getName() << endl;

		// ------------------------------- Step 6
		cout << "6. Select the house special and read a const item" << endl;

		restaurant.getMenu().addItem(&mansaf);
		restaurant.setHouseSpecial(0);

		const MenuItem* special = restaurant.getHouseSpecial();
		if (special != nullptr)
		{
			cout << "House special: " << special->getName()
				<< " | portions available: " << special->getPortions() << endl;

			Money twoPlatesTotal;
			if (special->priceForQuantity(2, twoPlatesTotal))
			{
				cout << "Price for two plates: ";
				twoPlatesTotal.print();
				cout << endl;
			}
		}

		else { cout << "House special wasn't set!" << endl; }

		{
			const MenuItem water("Water", "Bottled still water", Money(0, 500), 10);

			cout << "Water code: " << water.getCode() << endl;
			cout << "Water name: " << water.getName() << endl;

			cout << "Water price: " << endl;
			water.getPrice().print();
			cout << endl;

			cout << "Water portions: " << water.getPortions() << endl;
			cout << "Water describtion: " << water.getDescription() << endl;
		}

		// ------------------------------- Step 7
		cout << "7. Display the three item types and their price rules" << endl;
		mansaf.print();
		mintTea.print();
		baklava.print();

		Money drinkTotal;
		if (mintTea.priceForQuantity(1, drinkTotal))
		{
			cout << "Direct call: 1 large Mint tea = ";
			drinkTotal.print();
			cout << endl;
		}

		Money dessertTotal;
		if (baklava.priceForQuantity(3, dessertTotal))
		{
			cout << "Direct call: 3 Baklava (2 paid, 1 free) = ";
			dessertTotal.print();
			cout << endl;
		}

		// ------------------------------- Step 8
		cout << "8. Record ratings" << endl;

		Waiter waiter("Tariq");

		if (!waiter.hasRatings())
		{
			cout << "No rating for the waiter yet." << endl;
		}

		bool sixStars = mansaf.addRating(6);
		if (!sixStars)
		{
			cout << "The system refused the 6 stars rating for Mansaf." << endl;
		}

		mansaf.addRating(5); mansaf.addRating(4);
		baklava.addRating(5);
		waiter.addRating(4);

		double avg = 0.0;

		if (mansaf.getAverage(avg))
		{
			cout << "Menu Item '" << mansaf.getName() << "' has " << mansaf.getRatingCount() << " ratings. with average of: " << avg << endl;
		}

		if (baklava.getAverage(avg))
		{
			cout << "Menu Item '" << baklava.getName() << "' has " << baklava.getRatingCount() << " ratings. with average of: " << avg << endl;
		}

		if (waiter.getAverage(avg))
		{
			cout << "Waiter '" << waiter.getName() << "' has " << waiter.getRatingCount() << " ratings. with average of: " << avg << endl;
		}

		// ------------------------------- Step 9

		cout << "9. Fill and copy the menu" << endl;

		bool tryDuplicates = restaurant.getMenu().addItem(&mansaf); // --> this should give falase
		if (!tryDuplicates)
		{
			cout << "Adding an already existing item to the menu failed!" << endl;
		}
		
		restaurant.getMenu().addItem(&mintTea);
		restaurant.getMenu().addItem(&baklava);
		restaurant.getMenu().addItem(&bread);

		{
			MenuItem extra("Extra item", "Overflow test", Money(1, 0), 1);
			bool tryOverflow = restaurant.getMenu().addItem(&extra);
			if (!tryOverflow)
			{
				cout << "Menu full: Adding an overflowing item to the menu failed!" << endl;
			}
		}

		restaurant.getMenu().print();
		Money stockValue;
		for (int i = 0; i < restaurant.getMenu().getCount(); i++)
		{
			MenuItem* item = restaurant.getMenu().getItem(i);
			stockValue = stockValue.add(item->getPrice().multiply(item->getPortions()));
		}
		cout << "The Stock Value for the restaurant is: " << endl;
		stockValue.print(); cout << endl; 

		{
			Menu menuCopy(restaurant.getMenu());
			cout << "Menu copy capacity: " << menuCopy.getCapacity() << endl;
			cout << "Menu copy count: " << menuCopy.getCount() << endl;

			if (menuCopy.getItem(0) == restaurant.getMenu().getItem(0))
			{
				cout << "Both menus point to the same Menu Item at position 0" << endl;
			}
		}
		cout << "Proof that the main menu is intact after destroying the copy:" << endl;
		cout << "The name of the first menu item is:" << restaurant.getMenu().getItem(0)->getName() << endl;

		// ------------------------------- Step 10
		cout << "10. Seat the first group and record an order" << endl;

		int tableIndx = restaurant.seatGroup(3); // Group seated from 1-12

		cout << "Group seated at index: " << restaurant.getTableNumber(tableIndx) << endl;
		cout << "Table capacity at that index: " << restaurant.getTableCapacity(tableIndx) << endl;

		bool secondGroupSeat = restaurant.seatGroupAt(tableIndx, 1);
		if (!secondGroupSeat)
		{
			cout << "Seating the second group at the same spot failed due to it being occupied!" << endl;
		}

		int bigGroupSeat = restaurant.seatGroup(7);
		if (bigGroupSeat == -1)
		{
			cout << "Seating the big group failed due to it being big and the restaurant doesn't have a table that big!" << endl;
		}

		cout << "Mansaf portions before order: " << mansaf.getPortions() << endl;
 		restaurant.placeOrder(tableIndx, 0, 2);
		cout << "Mansaf portions after order: " << mansaf.getPortions() << endl;

		bool orderOutOfBound = restaurant.placeOrder(tableIndx, 0, 11);
		if (!orderOutOfBound)
		{
			cout << "The order wasn't done due to it being over the available portions" << endl;
			cout << "Table " << restaurant.getTableNumber(tableIndx) << " order quantity: " << restaurant.getTableOrderQuantity(tableIndx, 0) << endl;
			cout << "Mansaf portions (to prove nothing has changed: " << mansaf.getPortions() << endl;
		}

		// ------------------------------- Step 11
		cout << "11. Print the bill, confirm payment, and reuse the table" << endl;

		cout << "Table " << restaurant.getTableNumber(tableIndx) << " receipt" << endl;
		for (int pos = 0; pos < restaurant.getMenu().getCount(); pos++)
		{
			int qty = restaurant.getTableOrderQuantity(tableIndx, pos);
			if (qty > 0)
			{
				printReceipt(*restaurant.getMenu().getItem(pos), qty);
			}
		}
		Money subtotal = restaurant.getBillSubtotal(tableIndx);
		Money total = subtotal;
		addTip(total, 10);

		Money billShares[3];
		splitBill(total, 3, 3, billShares, 3);

		cout << "Bill total: "; total.print(); cout << endl;
		
		cout << "Bill Subtotal: "; subtotal.print();
		
		cout << "Tip: (10%) "; total.subtract(subtotal).print(); cout << endl;
		

		cout << "The Share each person should pay:";
		for (int i = 0; i < 3; i++)
		{
			billShares[i].print();
			cout << "//";
		}
		cout << endl;

		if (!restaurant.isTableAvailable(tableIndx))
		{
			cout << "After printing the bill, table is still occupied." << endl;
		}

		restaurant.completePayment(tableIndx);
		if (restaurant.isTableAvailable(tableIndx))
		{
			cout << "Payment completed; table is available." << endl;
		}

		//------------------
		int secondIdx = restaurant.seatGroup(2);

		restaurant.placeOrder(secondIdx, 0, 1);

		cout << "Table " << restaurant.getTableNumber(secondIdx) << " receipt" << endl;
		for (int pos = 0; pos < restaurant.getMenu().getCount(); pos++)
		{
			int qty = restaurant.getTableOrderQuantity(secondIdx, pos);
			if (qty > 0)
			{
				printReceipt(*restaurant.getMenu().getItem(pos), qty);
			}
		}

		Money subtotal2 = restaurant.getBillSubtotal(secondIdx);
		Money total2 = subtotal2;
		addTip(total2);
		Money tip2 = total2.subtract(subtotal2);

		cout << "Bill Subtotal: "; subtotal2.print(); cout << endl;
		cout << "Tip (0%): "; tip2.print(); cout << endl;
		cout << "Bill Total: "; total2.print(); cout << endl;
		cout << endl;

		cout << "Payment: one person pays the entire bill (not split)." << endl;
		cout << "Amount due: "; total2.print(); cout << endl;

		if (restaurant.completePayment(secondIdx) && restaurant.isTableAvailable(secondIdx))
		{
			cout << "Second payment completed; table " << restaurant.getTableNumber(secondIdx) << " is available again." << endl;
		}

		// ------------------------------- Step 12
		cout << "12. Print the night report" << endl;

		NightReport report;
		report.printReport(restaurant);

		// ------------------------------- Step 13
		cout << "13. Close the restaurant" << endl;
		restaurant.closeRestaurant();
 	}

	cout << "Live menu items after closing: " << MenuItem::getLiveItemCount() << endl;
	return 0;
}