#include "SearchUtil.h"
#include "Department.h"
#include "Course.h"
#include "Instructor.h"
#include "Student.h"
#include "User.h"

using namespace std;

Course* SearchUtil::findCourseByID(Department& dept, int courseID) {
    return dept.findCourse(courseID);
}

vector<Course*> SearchUtil::findCoursesByInstructor(Department& dept, const Instructor* instructor) {
    vector<Course*> result;
    if (instructor == nullptr) {
        return result;
    }
    for (Course* c : dept.getCourses()) {
        if (c != nullptr && c->getInstructor() == instructor) {
            result.push_back(c);
        }
    }
    return result;
}

Course* SearchUtil::findOwnedCourse(Department& dept, const Instructor* instructor, int courseID) {
    if (instructor == nullptr) {
        return nullptr;
    }
    Course* c = dept.findCourse(courseID);
    if (c != nullptr && c->getInstructor() == instructor) {
        return c;
    }
    return nullptr;
}

Student* SearchUtil::findStudentByID(Department& dept, int studentID) {
    for (User* u : dept.getUsers()) {
        if (u != nullptr && u->getID() == studentID && u->getRole() == "Student") {
            return static_cast<Student*>(u);
        }
    }
    return nullptr;
}