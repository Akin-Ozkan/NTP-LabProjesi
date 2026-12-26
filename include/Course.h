// Yazan: Mehmet Akif Ağlık
// Tarih: 24.12.2026
// Açıklama: Açılan bir dersin yapılabilecek işlemleri için class

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>

#include "CourseStatus.h"
#include "Enrollment.h"
#include "Instructor.h"
#include "Student.h"
#include "Assessment.h"
#include "GradingPolicy.h"

class Course {
    int courseID;
    string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    vector<Assessment*> assessments;
    vector<Enrollment> enrollments;
    GradingPolicy* policy;

public:
    Course(int courseID,
        const string& name,
        int credits,
        int capacity,
        Instructor* instructor,
        GradingPolicy* policy = nullptr);

    ~Course();

    int getID() const;
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printProperties() const;
    int getCredits() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    bool hasStudent(int studentID) const;
};

#endif