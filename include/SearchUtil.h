#ifndef SEARCHUTIL_H
#define SEARCHUTIL_H

#include <vector>

using namespace std;

class Department;
class Course;
class Instructor;
class Student;

class SearchUtil {
public:
    static Course* findCourseByID(Department& dept, int courseID);
    static vector<Course*> findCoursesByInstructor(Department& dept, const Instructor* instructor);
    static Course* findOwnedCourse(Department& dept, const Instructor* instructor, int courseID);
    static Student* findStudentByID(Department& dept, int studentID);
};

#endif