/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894

*/

#pragma once
#include <string>
#include "Table.h"
#include "Menu.h"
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

    friend class NightReport;

public:

    // Constructor
    Restaurant(int menuCapacity = 50);

    // Destructor
    ~Restaurant();

    // Setters

    bool setHouseSpecial(int menuPosition);

    // Getters

    Menu& getMenu();
    const Menu& getMenu() const;
    Table& getTable(int index);
    const Table& getTable(int index) const;
    int getTableCount() const;
    bool getIsOpen() const;

    const MenuItem* getHouseSpecial() const;

    Money getBillSubtotal(int tableIndex) const;

    int getAvailableTableCount() const;

    static int getMaxTables();

    // Functions
    void openRestaurant(int menuCapacity);

    void closeRestaurant();

    int seatGroup(int size);

    bool placeOrder(int tableIndex, int menuPosition, int quantity);

    bool completePayment(int tableIndex) ;

};  