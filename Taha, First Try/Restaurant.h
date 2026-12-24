/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151

*/

#pragma once
#include <iostream>
#include <string>
#include "Table.h"
#include "Menu.h"
#include "Money.h"
using namespace std;

class NightReport;

class Restaurant {
public:
    static const int MAX_TABLES = 20;

private:
    const string name;
    bool isOpen;
    Menu menu;
    Table tables[MAX_TABLES];
    const MenuItem* houseSpecial;

    friend class NightReport;

public:

    // Constructor
    Restaurant(int menuCapacity = 50) : name("DiningOut"), isOpen(false), menu(menuCapacity), houseSpecial(nullptr)
    {
        for (int i = 0; i < MAX_TABLES; i++)
        {
            tables[i].setNumber(i + 1);
        }
        cout << "[Create] Restaurant!" << endl;
    }

    // Destructor
    ~Restaurant()
    {
        if (isOpen)
        {
            closeRestaurant();
        }

        houseSpecial = nullptr;

        cout << "[Destroyed] Restaurant!" << endl;
    }

    // Setters

    bool setHouseSpecial(int menuPosition)
    {
        if (!menu.isValidPosition(menuPosition)) { return false; }
        if (houseSpecial != nullptr) { return false; } // So the house special won't be changed
        else
        {
            houseSpecial = menu.getItem(menuPosition);
            return true;
        }
    }

    // Getters

    Menu& getMenu()
    {
        return menu;
    }

    const Menu& getMenu() const
    {
        return menu;
    }

    int getTableCount() const
    {
        return MAX_TABLES;
    }

    bool getIsOpen() const
    {
        return isOpen;
    }

    const MenuItem* getHouseSpecial() const
    {
        return houseSpecial;
    }

    Money getBillSubtotal(int tableIndex) const
    {
        if (tableIndex < 0 || tableIndex >= getTableCount())
        {
            return Money();
        }
        else
        {
            return tables[tableIndex].calculateSubtotal(menu);
        }
    }

    int getAvailableTableCount() const
    {
        int available = 0;

        for (int i = 0; i < getTableCount(); i++)
        {
            if (tables[i].isAvailable())
            {
                available++;
            }
        }
        return available;
    }

    static int getMaxTables()
    {
        return MAX_TABLES;
    }

    // Functions
    void openRestaurant()
    {
        if (isOpen)
        {
            cout << "The restaurant is already open!" << endl;
        }
        else
        {
            isOpen = true;
            cout << "-------------Restaurant Opened-------------" << endl;
        }
    }

    void closeRestaurant()
    {
        if (!isOpen)
        {
            cout << "The restaurant is already closed!" << endl;
        }
        else
        {
            for (int i = 0; i < MAX_TABLES; i++)
            {
                if (!tables[i].isAvailable())
                {
                    tables[i].completePayment();
                }
            }

            isOpen = false;
            cout << "-----------------Restaurant Closed-----------------" << endl;
        }

    }

    int seatGroup(int size)
    {
        if (!isOpen || size <= 0 || size > 6)
        {
            cout << "Couldn't seat group!" << endl;
            return -1;
        }
        else
        {
            for (int i = 0; i < MAX_TABLES; i++)
            {
                if (tables[i].isAvailable() && size <= tables[i].getCapacity())
                {
                    tables[i].seatGroup(size);
                    return i;
                }
            }
            cout << "Couldn't seat group! No available seats found!" << endl;
            return -1;
        }
    }

    bool placeOrder(int tableIndex, int menuPosition, int quantity)
    {
        if (!isOpen || tableIndex < 0 || tableIndex >= MAX_TABLES || tables[tableIndex].isAvailable())
        {
            return false;
        }
        else if (!menu.isValidPosition(menuPosition) || quantity <= 0)
        {
            return false;
        }
        bool order_stat = tables[tableIndex].addOrder(menuPosition, quantity, menu);
        return order_stat;
    }

    bool completePayment(int tableIndex) 
    {
        if (!isOpen || tableIndex < 0 || tableIndex >= MAX_TABLES || tables[tableIndex].isAvailable())
        {
            return false;
        }

        bool payment_stat = tables[tableIndex].completePayment();
        return payment_stat;
    }


    // Helper functions
    int getTableNumber(int tableIndex) const
    {
        if (tableIndex < 0 || tableIndex >= MAX_TABLES)
        {
            return -1;
        }
        else
        {
            return tables[tableIndex].getNumber();
        }
    }

    int getTableCapacity(int tableIndex) const
    {
        if (tableIndex < 0 || tableIndex >= MAX_TABLES)
        {
            return 0;
        }
        else
        {
            return tables[tableIndex].getCapacity();
        }
    }

    bool isTableAvailable(int tableIndex) const
    {
        if (tableIndex < 0 || tableIndex >= MAX_TABLES)
        {
            return false;
        }
        else
        {
            return tables[tableIndex].isAvailable();
        }
    }

    int getTableOrderQuantity(int tableIndex, int menuPosition) const
    {
        if (tableIndex < 0 || tableIndex >= MAX_TABLES)
        {
            return 0;
        }
        else
        {
            return tables[tableIndex].getOrderQuantity(menuPosition);
        }
    }

    bool seatGroupAt(int tableIndex, int size)
    {
        if (tableIndex < 0 || tableIndex >= MAX_TABLES)
        {
            return false;
        }
        else
        {
            return tables[tableIndex].seatGroup(size);
        }
    }
};  