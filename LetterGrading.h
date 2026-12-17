/*
 * Author: Behice Berra Kucukcakir
 * Date: 16.12.2026
 * Description: Letter grading strategy.
 */

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

using namespace std;

class LetterGrading : public GradingPolicy {
public:
    string letterFor(
        double average, bool passed
    ) const override;
};

#endif

