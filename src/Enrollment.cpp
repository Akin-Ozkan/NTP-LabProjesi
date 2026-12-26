// Yazan: Mehmet Akif Ağlık
// Tarih: 26.12.2026
// Açıklama: Enrollment classının fonksiyon tanımlamaları

#include "Enrollment.h"
#include "Assessment.h"
#include "Exceptions.h"

#include <cmath>

using namespace std;

Enrollment::Enrollment(Student* student, int numAssessments): student(student),
    scores(numAssessments > 0 ? numAssessments : 0, 0.0),{}

void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= static_cast<int>(scores.size())) {
        throw NotFound("Geçersiz Değerlendirme indeksi.");
    }
    scores[index] = score;
}

double Enrollment::calculateAverage(vector<Assessment*>& assessments) {
    double total = 0.0;

    for (size_t i = 0; i < assessments.size(); ++i) {
        double score = (i < scores.size()) ? scores[i] : 0.0;
        total += assessments[i]->contribution(score);
    }

    if (total > 100.0) {
        total = 100.0;
    }

    average = round(total * 100.0) / 100.0;
    return average;
}

void Enrollment::setLetterGrade(string g) {
    letterGrade = g;
}

Student* Enrollment::getStudent() const {
    return student;
}

double Enrollment::getAverage() const {
    return average;
}

string Enrollment::getLetterGrade() const {
    return letterGrade;
}

const vector<double>& Enrollment::getScores() const {
    return scores;
}