/*
 * 20/12/2026
 * Written by Omurhan Isler.
 * Description: Abstract base class for system users (Student and Instructor).
 */

#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

class Department;

class User {
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;
public:
    User(int userID, const std::string& name, const std::string& username, const std::string& password);
    virtual ~User() = default;
    std::string getName() const;
    std::string getUsername() const;
    int getID() const;
    bool checkAccount(const std::string& user, const std::string& pass) const;
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties(std::ostream& os = std::cout) const = 0;
};

#endif // end USER_H
