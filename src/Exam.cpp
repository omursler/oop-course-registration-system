/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Implementation of the Exam class.
 */

#include "Exam.h"
#include <stdexcept>
#include <cmath>

using namespace std;

Exam::Exam(const string& name, double weight,
    double minScore)
    : Assessment(name, weight) {

    if (!isfinite(minScore) ||
        minScore < 0.0 || minScore > 100.0) {
        throw invalid_argument(
            "Minimum exam score must be between 0 and 100."
        );
    }

    this->minScore = minScore;
}

double Exam::getMaxScore() const {
    return 100.0;
}

// Calculates the weighted contribution of the exam.
double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}

// Checks the minimum passing score.
bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}
