/*
 * Author: Behice Berra Kucukcakir
 * Date: 17.12.2026
 * Description: Unit tests for Assessment and GradingPolicy classes.
 */

#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <limits>

#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

using namespace std;

bool isClose(double a, double b) {
    return fabs(a - b) < 1e-6;
}

int main() {
    cout << "=== WP-07 Unit Tests ===" << endl;

    // 1. Assessment calculation tests
    Exam midterm("Midterm", 30.0);
    Homework homework("Homework", 20.0, 10.0);
    Exam finalExam("Final", 50.0, 40.0);
    Project project("Project", 20.0, 15.0);

    assert(isClose(midterm.contribution(70.0), 21.0));
    assert(isClose(homework.contribution(8.0), 16.0));
    assert(isClose(finalExam.contribution(60.0), 30.0));

    // 2. Exam passing tests
    assert(finalExam.isPassing(60.0));
    assert(!finalExam.isPassing(35.0));

    // 3. Project bonus tests
    assert(isClose(project.getMaxScore(), 115.0));
    assert(isClose(project.contribution(110.0), 22.0));

    // 4. Polymorphism test
    Assessment* assessments[3];

    assessments[0] = new Exam("Exam", 30.0);
    assessments[1] = new Homework("Homework", 20.0, 10.0);
    assessments[2] = new Project("Project", 50.0, 10.0);

    assert(isClose(assessments[0]->contribution(80.0), 24.0));
    assert(isClose(assessments[1]->contribution(5.0), 10.0));
    assert(isClose(assessments[2]->contribution(90.0), 45.0));

    for (int i = 0; i < 3; i++) {
        delete assessments[i];
    }

    // 5. Invalid score tests
    bool exceptionCaught = false;

    try {
        homework.validateScore(11.0);
    }
    catch (const out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        midterm.validateScore(-5.0);
    }
    catch (const out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        project.validateScore(120.0);
    }
    catch (const out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        midterm.validateScore(numeric_limits<double>::quiet_NaN());
    }
    catch (const out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    // 6. Invalid constructor tests
    exceptionCaught = false;

    try {
        Exam invalid("Invalid", -10.0);
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        Homework invalid("Invalid", 20.0, 0.0);
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        Project invalid("Invalid", 20.0, -5.0);
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    // 7. LetterGrading tests
    GradingPolicy* letterPolicy = new LetterGrading();

    assert(letterPolicy->letterFor(67.00, true) == "DC");
    assert(letterPolicy->letterFor(67.00, false) == "FF");
    assert(letterPolicy->letterFor(90.00, true) == "AA");
    assert(letterPolicy->letterFor(89.99, true) == "BA");
    assert(letterPolicy->letterFor(84.996, true) == "BA");
    assert(letterPolicy->letterFor(49.99, true) == "FF");

    delete letterPolicy;

    // 8. PassFailGrading tests
    GradingPolicy* passFailPolicy = new PassFailGrading();

    assert(passFailPolicy->letterFor(60.00, true) == "YT");
    assert(passFailPolicy->letterFor(59.99, true) == "YZ");
    assert(passFailPolicy->letterFor(85.00, false) == "YZ");

    delete passFailPolicy;

    // 9. GradingPolicy polymorphism test
    GradingPolicy* policies[2];

    policies[0] = new LetterGrading();
    policies[1] = new PassFailGrading();

    assert(policies[0]->letterFor(90.0, true) == "AA");
    assert(policies[1]->letterFor(90.0, true) == "YT");

    delete policies[0];
    delete policies[1];

    cout << "All WP-07 tests passed successfully!" << endl;

    return 0;
}
