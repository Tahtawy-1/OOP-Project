#pragma once

/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894

*/
class MenuItem;

// OWNERSHIP: Menu owns its pointer array only (MenuItem** items).
// The MenuItem objects it points to are created outside Menu and must stay
// alive while the Menu uses them. Their creator destroys them after those
// uses end. Menu's destructor releases the pointer array and never deletes
// the items. The copy constructor allocates a new pointer array that points
// to the same items; it does not copy the items.
//
// Capacity must be 1 to 50 (see isValidCapacity). addItem returns false
// (menu unchanged) if the menu is full, the item is null, or its code is taken.

class Menu
{
private:
    static const int maxCapacity = 50;

    MenuItem** items;
    const int capacity;
    int count;

public:
    Menu(int cap = maxCapacity);
    Menu(const Menu& other);
    ~Menu();

    bool addItem(MenuItem* item);
    MenuItem* getItem(int position) const;

    int  getCapacity() const;
    int  getCount() const;
    bool isFull() const;
    bool isEmpty() const;
    bool isValidPosition(int position) const;
    int  findItem(int code) const;

    void print() const;

    static int getMaxCapacity();
    static bool isValidCapacity(int cap);
};
