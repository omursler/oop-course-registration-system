/*
 * Author: Behice Berra Kucukcakir
 * Date: 16.12.2026
 * Description: Letter grading rules.
 */

#include "LetterGrading.h"
#include <cmath>
#include <stdexcept>

using namespace std;

string LetterGrading::letterFor(
    double average, bool passed) const {

    if (!isfinite(average) ||
        average < 0.0 || average > 100.0) {
        throw invalid_argument("Invalid average.");
    }

    // A failed assessment results in FF.
    if (!passed) {
        return "FF";
    }

    // The average is rounded to two decimal places.
    double rounded = round(average * 100.0) / 100.0;

    if (rounded >= 90.0) return "AA";
    if (rounded >= 85.0) return "BA";
    if (rounded >= 80.0) return "BB";
    if (rounded >= 75.0) return "CB";
    if (rounded >= 70.0) return "CC";
    if (rounded >= 65.0) return "DC";
    if (rounded >= 60.0) return "DD";
    if (rounded >= 50.0) return "FD";

    return "FF";
}
