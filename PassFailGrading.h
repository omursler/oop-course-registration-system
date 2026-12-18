/*
 * Author: Behice Berra Kucukcakir
 * Date: 16.12.2026
 * Description: Pass/Fail grading strategy.
 */

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

using namespace std;

class PassFailGrading : public GradingPolicy {
public:
    string letterFor(
        double average, bool passed
    ) const override;
};

#endif

