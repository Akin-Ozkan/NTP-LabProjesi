#include "Course.h"

Course(int courseID,
    const string& name,
    int credits,
    int capacity,
    Instructor* instructor,
    GradingPolicy* policy = nullptr) {

}

~Course() {

}

int getID() const {

}
void addAssessment(Assessment* a) {

}

void setPolicy(GradingPolicy* p) {

}

void enroll(Student* s) {

}

void drop(int studentID) {

}

void startGrading() {

}

void enterScore(int studentID, int index, double score) {

}

void finalizeGrades() {

}

void printGradeList() const {

}

void printProperties() const {

}

int getCredits() const {

}

CourseStatus getStatus() const {

}

Instructor* getInstructor() const {

}

bool hasStudent(int studentID) const {

}