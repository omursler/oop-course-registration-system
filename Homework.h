/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Homework assessment class.
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

using namespace std;

class Homework : public Assessment {
private:
    double maxScore;

public:
    Homework(const string& name, double weight,
        double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
