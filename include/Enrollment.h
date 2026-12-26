// Yazan: Mehmet Akif Ağlık
// Tarih: 24.12.2026
// Açıklama: Bir öğrencinin ders kaydını, notlarını ve ortalamasını tutan class

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <vector>
#include <string>

#include "Student.h"
#include "Assessment.h"

using namespace std;

class Enrollment{
	Student* student;
	vector<double> scores;
	double average = 0;
	string letterGrade = "";

public:
	Enrollment(Student* student, int numAssessments = 0);

	void setScore(int index, double score);
	double calculateAverage(vector<Assessment*>& assessments);
	void setLetterGrade(string);
	Student* getStudent() const;
	double getAverage() const;
	string getLetterGrade() const;
	const vector<double>& getScores() const;

};

#endif
