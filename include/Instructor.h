#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include <string>
#include "User.h"

using namespace std;

class Department;

class Instructor : public User {
private:
    string title;

public:
    Instructor(int userID, const string& name, const string& username,
        const string& password, const string& title);
    ~Instructor() override;

    string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif