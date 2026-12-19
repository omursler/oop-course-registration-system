/*
 * Author: Behice Berra Kucukcakir
 * Date: 16.12.2026
 * Description: Abstract Strategy interface for grading policies.
 */

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

using namespace std;

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    virtual string letterFor(
        double average, bool passed
    ) const = 0;
};

#endif

