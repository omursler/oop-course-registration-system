/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Implementation of the Project class.
 */

#include "Project.h"
#include <stdexcept>
#include <cmath>

using namespace std;

Project::Project(const string& name, double weight,
    double bonusLimit)
    : Assessment(name, weight) {

    if (!isfinite(bonusLimit) || bonusLimit < 0.0) {
        throw invalid_argument(
            "Bonus limit cannot be negative."
        );
    }

    this->bonusLimit = bonusLimit;
}

// Maximum project score includes bonus points.
double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

// Bonus points are accepted, but contribution is divided by 100.
double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}
