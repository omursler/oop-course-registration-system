/*
 * 20/12/2026
 * Written by Omurhan Isler.
 * Description: Instructor user class derived from User.
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
#include <string>
#include <iostream>

class Instructor : public User {
private:
    std::string title;
public:
    Instructor(int userID, const std::string& name, const std::string& username, const std::string& password, const std::string& title);
    std::string getRole() const override;
    std::string getTitle() const;
    void setTitle(const std::string& title);
    void showMenu(Department& dept) override;
    void printProperties(std::ostream& os = std::cout) const override;
};

#endif // end INSTRUCTOR_H
