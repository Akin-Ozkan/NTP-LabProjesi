// created by Kerem on 12/24/2026
//kosullari tespit etmeye yarayan header

#ifndef PROJE_EXCEPTIONS_H
#define PROJE_EXCEPTIONS_H

#include <stdexcept>
#include <string>

class CourseFull : public std::runtime_error {
public:
    CourseFull(const std::string& msg = "Course is Full")
        : std::runtime_error(msg) {}
};

class DuplicateEnrollment : public std::runtime_error {
public:
    DuplicateEnrollment(const std::string& msg = "Student is already enrolled in this course")
        : std::runtime_error(msg) {}
};
class CreditLimit : public std::runtime_error {
public:
    CreditLimit(const std::string& msg = "Credit limit exceeded")
        : std::runtime_error(msg) {}
};

class InvalidWeight : public std::runtime_error {
public:
    InvalidWeight(const std::string& msg = "Invalid assessment weight")
        : std::runtime_error(msg) {}
};

class InvalidStatus : public std::runtime_error {
public:
    InvalidStatus(const std::string& msg = "Operation not allowed in current course status")
        : std::runtime_error(msg) {}
};

class InvalidScore : public std::runtime_error {
public:
    InvalidScore(const std::string& msg = "Score is out of valid range")
        : std::runtime_error(msg) {}
};
class NotFound : public std::runtime_error {
public:
    NotFound(const std::string& msg = "Record not found")
        : std::runtime_error(msg) {}
};

#endif