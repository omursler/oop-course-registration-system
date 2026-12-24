/*
 * 20/12/2026
 * Written by Omurhan Isler.
 * Description: Implementation of the Instructor class.
 */

#include "Instructor.h"
#include "InstructorMenu.h"
#include "Exceptions.h"

Instructor::Instructor(int userID, const std::string& name, const std::string& username, const std::string& password, const std::string& title) 
    : User(userID, name, username, password), title(title) {
    if (title.empty()) {
        throw ValidationException("Title cannot be empty.");
    }
}

std::string Instructor::getRole() const {
    return "Instructor"; 
}

std::string Instructor::getTitle() const { 
    return title;
}

void Instructor::setTitle(const std::string& title) {
    if(title.empty()) {
        throw ValidationException("Title cannot be empty.");
    }
    this->title = title;
}

void Instructor::showMenu(Department& dept) {
    InstructorMenu menu(*this, dept);
    menu.run();
}

void Instructor::printProperties(std::ostream& os) const {
    os << "ID: " << getID() << std::endl
       << "Title: " << title << std::endl
       << "Name: " << getName() << std::endl
       << "Username: " << getUsername() << std::endl
       << "Role: " << getRole() << std::endl;
}
