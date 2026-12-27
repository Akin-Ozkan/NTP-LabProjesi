// created by Kerem on 12/27/2026
// Student sinifi fonksiyonlari

#include "Student.h"
#include "StudentMenu.h"
#include <iostream>

using namespace std;

Student::Student(int userID, string name, string username, string password, int maxCredits)
    : User(userID, name, username, password) {
    this->maxCredits = maxCredits;
}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Student";
}

void Student::showMenu(Department& dept) {
    StudentMenu menu(dept, *this);
    menu.show();
}

void Student::printProperties() const {
    cout << "ID: " << userID << " | Ad: " << name
         << " | Rol: " << getRole() << " | Max Kredi: " << maxCredits << endl;
}