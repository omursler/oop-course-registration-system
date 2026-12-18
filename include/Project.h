/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Project assessment class with bonus points.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

using namespace std;

class Project : public Assessment {
private:
    double bonusLimit;

public:
    Project(const string& name, double weight,
        double bonusLimit = 0.0);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
