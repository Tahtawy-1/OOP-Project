/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#ifndef TABLE_H
#define TABLE_H

#include "Money.h"
#include "MenuItem.h"
#include "Menu.h"

class Table
{
private:
    static const int maxItems = 50;

    int  number = 0;
    int  capacity = 4;
    int  groupSize = 0;
    int  orders[maxItems] = {};
    bool used = false;
    int  guestsServed = 0;

public:
    Table() = default;

    bool setNumber(int num)
    {
        if (num < 1 || num > 20)
            return false;

        number = num;
        if (num <= 12)
            capacity = 4;
        else
            capacity = 6;
        return true;
    }

    int  getNumber() const
    {
        return number;
    }

    int  getCapacity() const
    {
        return capacity;
    }

    int  getGroupSize() const
    {
        return groupSize;
    }

    int  getGuestsServed() const
    {
        return guestsServed;
    }

    int  getOrderQuantity(int position) const
    {
        if (position < 0 || position >= maxItems)
            return 0;
        return orders[position];
    }

    bool isAvailable() const
    {
        return groupSize == 0;
    }

    bool wasUsed() const
    {
        return used;
    }

    bool seatGroup(int size)
    {
        if (!isAvailable())
            return false;
        if (size <= 0 || size > capacity)
            return false;

        groupSize = size;
        used = true;
        return true;
    }

    bool addOrder(int position, int quantity, Menu& menu)
    {
        if (isAvailable())
            return false;
        if (quantity <= 0)
            return false;
        if (!menu.isValidPosition(position))
            return false;

        MenuItem* item = menu.getItem(position);
        if (quantity > item->getPortions())
            return false;

        item->removePortions(quantity);
        orders[position] += quantity;
        return true;
    }

    Money calculateSubtotal(const Menu& menu) const
    {
        Money total;
        for (int i = 0; i < menu.getCount(); i++)
        {
            MenuItem* item = menu.getItem(i);
            Money linePrice = item->getPrice().multiply(orders[i]);
            total = total.add(linePrice);
        }
        return total;
    }

    bool completePayment()
    {
        if (isAvailable())
            return false;

        guestsServed += groupSize;
        groupSize = 0;
        for (int i = 0; i < maxItems; i++)
            orders[i] = 0;
        return true;
    }

    static int getMaxItems()
    {
        return maxItems;
    }
};

#endif
