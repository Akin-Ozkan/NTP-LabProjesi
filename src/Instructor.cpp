#include "Instructor.h"
#include "InstructorMenu.h"
#include <iostream>

using namespace std;

Instructor::Instructor(int userID, const string& name, const string& username,
    const string& password, const string& title)
    : User(userID, name, username, password), title(title) {
}

Instructor::~Instructor() {}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::showMenu(Department& dept) {
    InstructorMenu menu;
    menu.run(dept, *this);
}

void Instructor::printProperties() const {
    cout << "ID: " << getID() << ", Ad: " << title << " " << name << ", Rol: " << getRole() << "\n";
}