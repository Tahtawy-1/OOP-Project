/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al Hourani 20250315
Zaid Al Smadi 20250151
*/

#ifndef DININGOUT_MENUITEM_H
#define DININGOUT_MENUITEM_H

#include "Money.h"
#include <climits>
#include <cstddef>
#include <iostream>

class MenuItem {
private:
    static const int maxNameLength = 50;
    char name[maxNameLength + 1];
    char* description;
    const int code;
    Money price;
    int portions;
    inline static int liveItemCount = 0;
    inline static int nextCode = 101;

public:
    MenuItem() : MenuItem("Unnamed", "", Money(), 0) {}

    MenuItem(const char* name, const char* description,
             const Money& price, int portions = 0)
        : name{}, description(new char[1]{'\0'}), code(nextCode++),
          price(), portions(0) {
        setName("Unnamed");
        setName(name);
        setDescription(description);
        setPrice(price);
        setPortions(portions);
        ++liveItemCount;
        std::cout << "[create] MenuItem #" << code << " (" << this->name << ")\n";
    }

    MenuItem(const MenuItem& other)
        : name{}, description(new char[1]{'\0'}), code(nextCode++),
          price(other.price), portions(other.portions) {
        setName(other.name);
        setDescription(other.description);
        ++liveItemCount;
        std::cout << "[create] MenuItem #" << code << " (" << name << ")\n";
    }

    ~MenuItem() {
        std::cout << "[destroy] MenuItem #" << code << " (" << name << ")\n";
        delete[] description;
        --liveItemCount;
    }

    const char* getName() const { return name; }
    const char* getDescription() const { return description; }
    int getCode() const { return code; }
    const Money& getPrice() const { return price; }
    int getPortions() const { return portions; }

    MenuItem& setName(const char* name) {
        if (name == nullptr) return *this;
        int length = 0;
        while (length <= maxNameLength && name[length] != '\0') ++length;
        if (length == 0 || length > maxNameLength) return *this;
        for (int i = 0; i <= length; ++i) this->name[i] = name[i];
        return *this;
    }

    MenuItem& setPrice(const Money& price) {
        if (price.getFils() >= 0) this->price = price;
        return *this;
    }

    MenuItem& setPortions(int portions) {
        if (portions >= 0) this->portions = portions;
        return *this;
    }

    bool setDescription(const char* description) {
        if (description == nullptr) return false;
        std::size_t length = 0;
        while (description[length] != '\0') ++length;
        char* replacement = new char[length + 1];
        for (std::size_t i = 0; i <= length; ++i) replacement[i] = description[i];
        delete[] this->description;
        this->description = replacement;
        return true;
    }

    bool addPortions(int quantity = 1) {
        if (quantity <= 0 || quantity > INT_MAX - portions) return false;
        portions += quantity;
        return true;
    }

    bool removePortions(int quantity) {
        if (quantity <= 0 || quantity > portions) return false;
        portions -= quantity;
        return true;
    }

    bool priceForQuantity(int quantity, Money& total) const {
        if (quantity <= 0) return false;
        int unitFils = price.getFils();
        if (unitFils < 0 || unitFils > INT_MAX / quantity) return false;
        return total.setFils(unitFils * quantity);
    }

    void print() const {
        std::cout << '#' << code << ' ' << name << " | ";
        price.print();
        std::cout << " base | stock " << portions << " | " << description;
    }

    static int getMaxNameLength() { return maxNameLength; }
    static int getLiveItemCount() { return liveItemCount; }
    static int getNextCode() { return nextCode; }
};

#endif
