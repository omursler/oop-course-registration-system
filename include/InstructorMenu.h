/*
 * 21/12/2026
 * Written by Omurhan Isler
 *
 */

#ifndef INSTRUCTORMENU_H
#define INSTRUCTORMENU_H

#include <string>
#include <vector>
#include "Menu.h"

class Instructor;
class Department;
class Course;

class InstructorMenu : public Menu {
private:
    Instructor& instructor;
    Department& dept;
    Course* selectOwnCourse() const;
    void showMyCourses() const;
    void addAssessment();
    void changeGradingPolicy();
    void startGrading();
    void enterScore();
    void finalizeGrades();
    void showGradeList() const;
    void showMyInfo() const;
protected:
    std::string getTitle() const override;
    std::vector<std::string> getOptions() const override;
    void handleChoice(int choice) override;
public:
    InstructorMenu(Instructor& instructor, Department& dept); 
};

#endif // end INSTRUCTORMENU_H
