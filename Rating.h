#ifndef DININGOUT_RATING_H
#define DININGOUT_RATING_H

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

#endif
