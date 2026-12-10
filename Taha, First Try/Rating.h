#pragma once

/*
Zaid Yaseen 20250187
Rawad almanasra 20250192
Taha Amro 20250894

*/

class Rating {
private:
    static const int minRating = 1;
    static const int maxRating = 5;

    int ratingSum;
    int ratingCount;

public:
    Rating();

    bool addRating(int value);

    int getRatingSum() const;
    int getRatingCount() const;
    bool hasRatings() const;
    bool getAverage(double& average) const;

    void printRating() const;

    static int getMinRating();
    static int getMaxRating();

};

