/*
 * Author: Behice Berra Kucukcakir
 * Date: 16.12.2026
 * Description: Pass/Fail grading rules.
 */

#include "PassFailGrading.h"
#include <cmath>
#include <stdexcept>

using namespace std;

string PassFailGrading::letterFor(
    double average, bool passed) const {

    if (!isfinite(average) ||
        average < 0.0 || average > 100.0) {
        throw invalid_argument("Invalid average.");
    }

    double rounded = round(average * 100.0) / 100.0;

    // YT requires an average of at least 60 and passing all assessments.
    if (passed && rounded >= 60.0) {
        return "YT";
    }

    return "YZ";
}
