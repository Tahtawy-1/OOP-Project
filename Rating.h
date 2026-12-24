#ifndef DININGOUT_RATING_H
#define DININGOUT_RATING_H

/*
Zaid Smadi 20250151
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894
Adi Al-Hourani
*/

#include <iostream>

class Rating {
private:
    static const int minRating = 1;
    static const int maxRating = 5;

    int ratingSum;
    int ratingCount;

public:
    Rating() : ratingSum(0), ratingCount(0) {
        std::cout << "[create] Rating\n";
    }

    // a copy is a new item or waiter, so it starts with no ratings
    Rating(const Rating&) : ratingSum(0), ratingCount(0) {
        std::cout << "[create] Rating\n";
    }

    ~Rating() {
        std::cout << "[destroy] Rating\n";
    }

    bool addRating(int stars) {
        if (stars < minRating || stars > maxRating) {
            return false;
        }
        ratingSum += stars;
        ratingCount++;
        return true;
    }
};

#endif
