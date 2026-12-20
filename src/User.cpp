/*
 * 20/12/2026
 * Written by Omurhan Isler.
 * Description: Implementation of the abstract User base class.
 */

#include "User.h"
#include "Exceptions.h"

User::User(int userID, const std::string& name, const std::string& username, const std::string& password) 
    : userID(userID), name(name), username(username), password(password) {
    
    if (userID <= 0) {
        throw ValidationException("User ID must be positive.");
    } else if(name.empty()) {
        throw ValidationException("Name cannot be empty.");
    } else if(username.empty()) {
        throw ValidationException("Username cannot be empty.");
    } else if(password.empty()) {
        throw ValidationException("Password cannot be empty.");
    }
}

int User::getID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getUsername() const {
    return username;
}

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return (username == user && password == pass);
}

