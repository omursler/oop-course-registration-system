/*
 * 20/12/2026
 * Written by Omurhan Isler
 *
 */

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

class SystemException : public std::runtime_error {
public:
    explicit SystemException(const std::string& msg)
        : std::runtime_error(msg) {}
};

class AuthException : public SystemException {
public:
    explicit AuthException(const std::string& msg) 
        : SystemException(msg) {}
};

class ValidationException : public SystemException {
public: 
    explicit ValidationException(const std::string& msg)
        : SystemException(msg) {}
};

class CourseRuleException : public SystemException {
public: 
    explicit CourseRuleException(const std::string& msg)
        : SystemException(msg) {}
};

class NotFoundException : public SystemException {
public: 
    explicit NotFoundException(const std::string& msg)
        : SystemException(msg) {}
};

#endif // end EXCEPTIONS_H
