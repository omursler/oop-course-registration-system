/*
 * Author: Behice Berra Kucukcakir
 * Date: 15.12.2026
 * Description: Abstract base class for course assessments.
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

using namespace std;

class Assessment {
private:
    string name;
    double weight;

public:
    Assessment(const string& name, double weight);
    virtual ~Assessment();

    string getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;

    void validateScore(double score) const;
    virtual bool isPassing(double score) const;
};

#endif
