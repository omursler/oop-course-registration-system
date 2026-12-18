/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Implementation of the Homework class.
 */

#include "Homework.h"
#include <stdexcept>
#include <cmath>

using namespace std;

Homework::Homework(const string& name, double weight,
    double maxScore)
    : Assessment(name, weight) {

    if (!isfinite(maxScore) || maxScore <= 0.0) {
        throw invalid_argument(
            "Maximum homework score must be greater than zero."
        );
    }

    this->maxScore = maxScore;
}

double Homework::getMaxScore() const {
    return maxScore;
}

// Calculates the weighted homework contribution.
double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / maxScore;
}
