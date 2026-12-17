/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Implementation of the Assessment abstract class.
 */

#include "Assessment.h"
#include <stdexcept>
#include <cmath>
#include <string>

using namespace std;

Assessment::Assessment(const string& name, double weight) {
    if (name.empty()) {
        throw invalid_argument("Assessment name cannot be empty.");
    }

    if (!isfinite(weight) || weight <= 0.0) {
        throw invalid_argument("Weight must be greater than zero.");
    }

    this->name = name;
    this->weight = weight;
}

Assessment::~Assessment() {}

string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

// Checks whether the score is within the valid range.
void Assessment::validateScore(double score) const {
    if (!isfinite(score) ||
        score < 0.0 ||
        score > getMaxScore()) {

        throw out_of_range(
            "Score must be between 0 and " +
            to_string(getMaxScore()) + "."
        );
    }
}

// By default, every valid score is considered passing.
bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}
