#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include <iostream>

using namespace std;

Department::Department(const string& name) : name(name) {}

Department::~Department() {
    for (User* u : users) {
        delete u;
    }
    users.clear();

    for (Course* c : courses) {
        delete c;
    }
    courses.clear();
}

const vector<User*>& Department::getUsers() const {
    return users;
}

const vector<Course*>& Department::getCourses() const {
    return courses;
}

void Department::addUser(User* user) {
    if (user != nullptr) {
        users.push_back(user);
    }
}

void Department::addCourse(Course* course) {
    if (course != nullptr) {
        courses.push_back(course);
    }
}

User* Department::login(const string& user, const string& pass) {
    for (User* u : users) {
        if (u != nullptr && u->checkAccount(user, pass)) {
            return u;
        }
    }
    cout << "Hatali kullanici adi veya sifre.\n";
    return nullptr;
}

Course* Department::findCourse(int courseID) {
    for (Course* c : courses) {
        if (c != nullptr && c->getID() == courseID) {
            return c;
        }
    }
    cout << "Ders bulunamadi.\n";
    return nullptr;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        return;
    }

    Course* c = findCourse(courseID);
    if (c == nullptr) {
        return;
    }

    int currentCredits = totalCredits(s->getID());
    if (currentCredits + c->getCredits() > s->getMaxCredits()) {
        cout << "Kredi siniri asildi.\n";
        return;
    }

    c->enroll(s);
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (Course* c : courses) {
        if (c != nullptr && c->hasStudent(studentID)) {
            total += c->getCredits();
        }
    }
    return total;
}