#pragma once

/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894

*/

class Money;

class Drink {
public:
    enum CupSize { small, medium, large };

private:
    static const int largeSurchargeFils = 500;

    CupSize cupSize;
    bool hot;

public:
    Drink(CupSize cupSize = medium, bool hot = false);

    CupSize getCupSize() const;
    bool isHot() const;

    bool setCupSize(CupSize cupSize);
    void setHot(bool hot);

    bool priceForQuantity(const Money& unitPrice, int quantity, Money& total) const;

    static int getLargeSurchargeFils();

};

