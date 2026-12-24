/*
 * Author: Behice Berra Kucukcakir
 * Date: 22.12.2026
 * Description: End-to-end system scenario and rule validation tests.
 */

#include <iostream>
#include <string>
#include <stdexcept>

#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Exceptions.h"

using namespace std;

int passedTests = 0;
int failedTests = 0;

// Checks whether the expected exception is thrown.
template <typename ExceptionType, typename Function>
void checkThrows(Function function, const string& testName)
{
    try
    {
        function();
        cout << "[FAIL] " << testName << endl;
        failedTests++;
    }
    catch (const ExceptionType&)
    {
        cout << "[PASS] " << testName << endl;
        passedTests++;
    }
    catch (...)
    {
        cout << "[FAIL] " << testName
            << " - unexpected exception" << endl;
        failedTests++;
    }
}

// Checks a condition and prints the result.
void check(bool condition, const string& testName)
{
    if (condition)
    {
        cout << "[PASS] " << testName << endl;
        passedTests++;
    }
    else
    {
        cout << "[FAIL] " << testName << endl;
        failedTests++;
    }
}

int main()
{
    cout << "======================================" << endl;
    cout << " WP-13 END-TO-END SCENARIO TESTS" << endl;
    cout << "======================================" << endl;

    // Department owns all users and courses added to it.
    Department department("Computer Engineering");

    Instructor* instructor =
        new Instructor(900, "Test Instructor",
            "instructor", "1234", "Dr.");

    Student* student1 =
        new Student(101, "Student One",
            "student1", "1234", 6);

    Student* student2 =
        new Student(102, "Student Two",
            "student2", "1234", 30);

    Student* student3 =
        new Student(103, "Student Three",
            "student3", "1234", 30);

    Student* student4 =
        new Student(104, "Student Four",
            "student4", "1234", 6);

    department.addUser(instructor);
    department.addUser(student1);
    department.addUser(student2);
    department.addUser(student3);
    department.addUser(student4);

    // ------------------------------------------------
    // RULE 1: Duplicate enrollment and course capacity
    // ------------------------------------------------

    cout << "\n--- RULE 1: ENROLLMENT RULES ---" << endl;

    Course* course1 =
        new Course(1, "Programming", 3, 1, instructor);

    course1->addAssessment(new Exam("Final Exam", 100, 50));

    department.addCourse(course1);

    department.enroll(student1, 1);

    check(course1->getEnrolledCount() == 1,
        "Student can enroll in an available course");

    checkThrows<CourseRuleException>(
        [&]()
        {
            department.enroll(student1, 1);
        },
        "Duplicate enrollment is rejected");

    check(course1->getEnrolledCount() == 1,
        "Duplicate enrollment does not increase enrollment count");

    checkThrows<CourseRuleException>(
        [&]()
        {
            department.enroll(student2, 1);
        },
        "Course capacity cannot be exceeded");

    check(course1->getEnrolledCount() == 1,
        "Enrollment count stays within course capacity");


    // ------------------------------------------------
    // RULE 2: Maximum credit limit
    // ------------------------------------------------

    cout << "\n--- RULE 2: MAXIMUM CREDIT LIMIT ---" << endl;

    Course* course2 =
        new Course(2, "Data Structures", 4, 10, instructor);

    course2->addAssessment(new Exam("Final Exam", 100, 50));

    Course* course3 =
        new Course(3, "Algorithms", 3, 10, instructor);

    course3->addAssessment(new Exam("Final Exam", 100, 50));

    department.addCourse(course2);
    department.addCourse(course3);

    // Student 4 has a maximum of 6 credits and no prior courses.
    department.enroll(student4, 2);

    check(department.totalCredits(student4->getID()) == 4,
        "Student credit total is calculated correctly");

    checkThrows<CourseRuleException>(
        [&]()
        {
            department.enroll(student4, 3);
        },
        "Enrollment exceeding maxCredits is rejected");

    check(department.totalCredits(student4->getID()) == 4,
        "Rejected enrollment does not increase total credits");


    // ------------------------------------------------
    // RULE 3: Assessment weight validation
    // ------------------------------------------------

    cout << "\n--- RULE 3: ASSESSMENT WEIGHTS ---" << endl;

    Course* course4 =
        new Course(4, "Weight Test", 3, 10, instructor);

    department.addCourse(course4);

    course4->addAssessment(new Exam("Midterm", 60, 40));

    check(course4->getTotalWeight() == 60,
        "Assessment weight is added correctly");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course4->startGrading();
        },
        "Grading cannot start when total weight is below 100");

    check(course4->getStatus() == CourseStatus::Open,
        "Course remains Open after failed grading transition");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course4->addAssessment(
                new Homework("Extra Homework", 50, 100));
        },
        "Assessment weights cannot exceed 100");

    check(course4->getTotalWeight() == 60,
        "Rejected assessment does not change total weight");

    course4->addAssessment(new Homework("Homework", 40, 100));

    check(course4->getTotalWeight() == 100,
        "Assessment weights can reach exactly 100");

    course4->startGrading();

    check(course4->getStatus() == CourseStatus::Grading,
        "Grading starts when total assessment weight is 100");


    // ------------------------------------------------
    // RULE 4: Course state transitions and final grading
    // ------------------------------------------------

    cout << "\n--- RULE 4: COURSE STATE TRANSITIONS ---" << endl;

    Course* course5 =
        new Course(5, "End-to-End Test", 3, 10, instructor);

    course5->addAssessment(new Exam("Final Exam", 50, 50));
    course5->addAssessment(new Homework("Project Homework", 50, 100));

    department.addCourse(course5);

    department.enroll(student2, 5);
    department.enroll(student3, 5);

    check(course5->getStatus() == CourseStatus::Open,
        "New course starts in Open state");

    // Scores cannot be entered while course is still Open.
    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->enterScore(102, 0, 80);
        },
        "Entering scores is blocked while course is Open");

    // Transition Open -> Grading before entering scores.
    course5->startGrading();

    check(course5->getStatus() == CourseStatus::Grading,
        "Course changes from Open to Grading");

    // Invalid score must not be accepted.
    checkThrows<out_of_range>(
        [&]()
        {
            course5->enterScore(102, 0, 101);
        },
        "Score above the maximum is rejected");

    // Invalid assessment index.
    checkThrows<ValidationException>(
        [&]()
        {
            course5->enterScore(102, 5, 80);
        },
        "Invalid assessment index is rejected");

    // Enter valid scores while in Grading state.
    course5->enterScore(102, 0, 80);
    course5->enterScore(102, 1, 90);

    course5->enterScore(103, 0, 40);
    course5->enterScore(103, 1, 90);

    check(course5->getEnrollment(102).getScore(0) == 80,
        "Valid exam score is stored");

    check(course5->getEnrollment(102).getScore(1) == 90,
        "Valid homework score is stored");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->startGrading();
        },
        "Course cannot start grading twice");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->enroll(student1);
        },
        "Enrollment is blocked during Grading state");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->drop(102);
        },
        "Dropping a student is blocked during Grading state");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->addAssessment(
                new Homework("Late Homework", 1, 100));
        },
        "Adding an assessment is blocked during Grading state");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->setPolicy(new PassFailGrading());
        },
        "Changing grading policy is blocked during Grading state");

    course5->finalizeGrades();

    check(course5->getStatus() == CourseStatus::Finalized,
        "Course changes from Grading to Finalized");

    check(course5->getEnrollment(102).getLetterGrade() == "BA",
        "Passing student receives the correct letter grade");

    check(course5->getEnrollment(103).getLetterGrade() == "FF",
        "Student failing the exam receives FF");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->finalizeGrades();
        },
        "Finalized course cannot be finalized again");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->enterScore(102, 0, 90);
        },
        "Scores cannot be changed after finalization");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->enroll(student1);
        },
        "Enrollment is blocked after finalization");

    checkThrows<CourseRuleException>(
        [&]()
        {
            course5->drop(102);
        },
        "Dropping a student is blocked after finalization");

    check(course5->getStatus() == CourseStatus::Finalized,
        "Course remains Finalized after rejected operations");


    // ------------------------------------------------
    // ADDITIONAL SCENARIO: PassFailGrading strategy
    // ------------------------------------------------

    cout << "\n--- ADDITIONAL SCENARIO: PASS/FAIL POLICY ---" << endl;

    Course* course6 =
        new Course(6, "Pass Fail Test", 3, 10, instructor);

    course6->addAssessment(new Exam("Final Exam", 100, 50));
    course6->setPolicy(new PassFailGrading());

    department.addCourse(course6);

    department.enroll(student2, 6);
    department.enroll(student3, 6);

    course6->startGrading();

    course6->enterScore(102, 0, 70);
    course6->enterScore(103, 0, 40);

    course6->finalizeGrades();

    check(course6->getEnrollment(102).getLetterGrade() == "YT",
        "Passing student receives YT with PassFailGrading");

    check(course6->getEnrollment(103).getLetterGrade() == "YZ",
        "Failing student receives YZ with PassFailGrading");


    // ------------------------------------------------
    // ADDITIONAL SCENARIO: Invalid course operations
    // ------------------------------------------------

    cout << "\n--- ADDITIONAL SCENARIO: INVALID OPERATIONS ---" << endl;

    checkThrows<ValidationException>(
        [&]()
        {
            department.enroll(nullptr, 1);
        },
        "Null student enrollment is rejected");

    checkThrows<NotFoundException>(
        [&]()
        {
            department.findCourse(999);
        },
        "Non-existing course search is rejected");

    checkThrows<NotFoundException>(
        [&]()
        {
            department.drop(999, 1);
        },
        "Dropping a non-enrolled student is rejected");


    // ------------------------------------------------
    // TEST SUMMARY
    // ------------------------------------------------

    cout << "\n======================================" << endl;
    cout << " WP-13 TEST SUMMARY" << endl;
    cout << "======================================" << endl;

    cout << "Passed tests: " << passedTests << endl;
    cout << "Failed tests: " << failedTests << endl;
    cout << "Total tests : " << passedTests + failedTests << endl;

    if (failedTests == 0)
    {
        cout << "\nAll WP-13 tests passed successfully!" << endl;
    }
    else
    {
        cout << "\nSome WP-13 tests failed. Check the results above." << endl;
    }

    return failedTests == 0 ? 0 : 1;
}