/*
 * 21/12/2026
 * Written by Omurhan Isler
 *
 */

#ifndef STUDENTMENU_H
#define STUDENTMENU_H

#include "Menu.h"
#include <string>
#include <vector>

class Student;
class Department;

class StudentMenu : public Menu{
private:
    Student& student;
    Department& dept;
    void listCourses() const;
    void enrollCourse();
    void dropCourse();
    void showMyCoursesAndGrades() const;
    void showMyInfo() const;
protected:
    std::string getTitle() const override;
    std::vector<std::string> getOptions() const override;
    void handleChoice(int choice) override;
public:
    StudentMenu(Student& student, Department& dept);
};


#endif // end STUDENTMENU_H
