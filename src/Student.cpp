/*
 * 20/12/2026
 * Written by Omurhan Isler.
 * Description: Implementation of the Student class.
 */

#include "Student.h"
#include "StudentMenu.h"
#include "Exceptions.h"
#include <ostream>

Student::Student(int userID, const std::string& name, const std::string& username, const std::string& password, int maxCredits) 
    : User(userID, name, username, password), maxCredits(maxCredits) {
        if (maxCredits <= 0) {
            throw ValidationException("Maximum credits must be positive.");
        }
}

std::string Student::getRole() const {
    return "Student";
}

void Student::setMaxCredits(int maxCredits) {
    if (maxCredits <= 0) {
        throw ValidationException("Maximum credits must be positive.");
    }
    this->maxCredits = maxCredits;
}

int Student::getMaxCredits() const {
    return maxCredits;
}

void Student::showMenu(Department& dept) {
    StudentMenu menu(*this, dept);
    menu.run();
}

void Student::printProperties(std::ostream& os) const {
    os << "ID: " << getID() << std::endl
       << "Name: " << getName() << std::endl
       << "Username: " << getUsername() << std::endl
       << "Role: " << getRole() << std::endl
       << "Max Credits: " << maxCredits << std::endl;
}
