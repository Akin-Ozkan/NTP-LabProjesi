#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

using namespace std;

class User;
class Student;
class Course;

class Department {
private:
    string name;
    vector<User*> users;
    vector<Course*> courses;

public:
    explicit Department(const string& name);
    ~Department();

    const vector<User*>& getUsers() const;
    const vector<Course*>& getCourses() const;
    void addUser(User* user);
    void addCourse(Course* course);

    User* login(const string& user, const string& pass);
    Course* findCourse(int courseID);
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;
};

#endif