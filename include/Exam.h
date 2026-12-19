/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Exam assessment class.
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

using namespace std;

class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(const string& name, double weight,
        double minScore = 0.0);

    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif
