/*
 * 20/12/2026
 * Written by Omurhan Isler.
 * Description: Student user class derived from User.
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include <string>
#include <iostream>

class Student : public User {
private:
    int maxCredits;
public:
    Student(int userID, const std::string& name, const std::string& username, const std::string& password, int maxCredits = 30);
    std::string getRole() const override;
    void setMaxCredits(int maxCredits);
    int getMaxCredits() const;
    void showMenu(Department& dept) override;
    void printProperties(std::ostream& os = std::cout) const override;
};

#endif // end STUDENT_H
