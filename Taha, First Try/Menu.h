/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#ifndef MENU_H
#define MENU_H

#include <iostream>
#include "Money.h"
#include "MenuItem.h"
using namespace std;

class Menu
{
private:
    static const int maxCapacity = 50;

    MenuItem** items;
    int capacity;
    int count;

public:
    Menu(int cap = maxCapacity)
    {
        if (isValidCapacity(cap))
            capacity = cap;
        else
            capacity = maxCapacity;

        count = 0;
        items = new MenuItem*[capacity];
        for (int i = 0; i < capacity; i++)
            items[i] = nullptr;
        cout << "[create] Menu (capacity " << capacity << ")" << endl;
    }

    Menu(const Menu& other)
    {
        capacity = other.capacity;
        count = other.count;
        items = new MenuItem*[capacity];
        for (int i = 0; i < capacity; i++)
            items[i] = other.items[i];
        cout << "[create] Menu (copy)" << endl;
    }

    ~Menu()
    {
        delete[] items;
        cout << "[destroy] Menu (pointer array only)" << endl;
    }

    bool addItem(MenuItem* item)
    {
        if (item == nullptr)
            return false;
        if (isFull())
            return false;
        if (findItem(item->getCode()) != -1)
            return false;

        items[count] = item;
        count++;
        return true;
    }

    MenuItem* getItem(int position) const
    {
        if (!isValidPosition(position))
            return nullptr;
        return items[position];
    }

    int getCapacity() const
    {
        return capacity;
    }

    int getCount() const
    {
        return count;
    }

    bool isFull() const
    {
        return count == capacity;
    }

    bool isEmpty() const
    {
        return count == 0;
    }

    bool isValidPosition(int position) const
    {
        return position >= 0 && position < count;
    }

    int findItem(int code) const
    {
        for (int i = 0; i < count; i++)
        {
            if (items[i]->getCode() == code)
                return i;
        }
        return -1;
    }

    Money getStockValue() const
    {
        Money total;
        for (int i = 0; i < count; i++)
        {
            Money itemValue = items[i]->getPrice().multiply(items[i]->getPortions());
            total = total.add(itemValue);
        }
        return total;
    }

    void print() const
    {
        for (int i = 0; i < count; i++)
        {
            cout << "  " << i + 1 << ". #" << items[i]->getCode() << " ";
            cout << items[i]->getName() << " | ";
            items[i]->getPrice().print();
            cout << " base | stock " << items[i]->getPortions();
            cout << " | " << items[i]->getDescription() << endl;
        }
    }

    static int getMaxCapacity()
    {
        return maxCapacity;
    }

    static bool isValidCapacity(int cap)
    {
        return cap >= 1 && cap <= maxCapacity;
    }
};

#endif
