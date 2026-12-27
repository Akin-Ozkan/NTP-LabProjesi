// Yazan: Mehmet Akif Ağlık
// Tarih: 26.12.2026
// Açıklama: Course classının fonksiyon tanımlamaları

#include "Course.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "Student.h"
#include "Exceptions.h"
#include <iomanip>
#include <iostream>

using namespace std;

Course::Course(int courseID,
    const string& name,
    int credits,
    int capacity,
    Instructor* instructor,
    GradingPolicy* policy)
    : courseID(courseID),
    name(name),
    credits(credits),
    capacity(capacity),
    status(CourseStatus::Open),
    instructor(instructor),
    policy(policy) {
}

Course::~Course() {
    for (Assessment* a : assessments) {
        delete a;
    }
    assessments.clear();

}

int Course::getID() const {
    return courseID;
}

int Course::getCredits() const {
    return credits;
}

CourseStatus Course::getStatus() const {
    return status;
}

Instructor* Course::getInstructor() const {
    return instructor;
}

bool Course::hasStudent(int studentID) const {
    for (const Enrollment& e : enrollments) {
        if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
            return true;
        }
    }
    return false;
}

void Course::addAssessment(Assessment* a) {
    if (status != CourseStatus::Open) {
        throw InvalidStatus("Değerlendirme yalnızca ders açık durumdayken eklenebilir.");
    }
    if (a == nullptr || a->getWeight() <= 0.0) {
        throw InvalidWeight("Değerlendirme ağırlığı 0'dan büyük olmalıdır.");
    }

    double totalWeight = 0.0;
    for (Assessment* existing : assessments) {
        totalWeight += existing->getWeight();
    }

    if (totalWeight + a->getWeight() > 100.0 + 1e-9) {
        throw InvalidWeight("Toplam ağırlık 100'ü aşamaz.");
    }

    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    if (status != CourseStatus::Open) {
        throw InvalidStatus("Notlandırma politikası yalnızca ders açık durumdayken değiştirilebilir.");
    }
    if (p == nullptr) {
        return;
    }
    policy = p;
}

void Course::enroll(Student* s) {
    if (status != CourseStatus::Open) {
        throw InvalidStatus("Öğrenci kaydı yalnızca ders açık durumdayken yapılabilir.");
    }
    if (s == nullptr) {
        throw NotFound("Geçersiz öğrenci.");
    }
    if (static_cast<int>(enrollments.size()) >= capacity) {
        throw CourseFull("Ders kapasitesi dolu.");
    }
    if (hasStudent(s->getID())) {
        throw DuplicateEnrollment("Öğrenci bu derse zaten kayıtlı.");
    }

    enrollments.emplace_back(s, static_cast<int>(assessments.size()));
}

void Course::drop(int studentID) {
    if (status != CourseStatus::Open) {
        throw InvalidStatus("Ders bırakma yalnızca ders açık durumdayken yapılabilir.");
    }

    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent() != nullptr &&
            enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + static_cast<long long>(i));
            return;
        }
    }

    throw NotFound("Öğrenci bu derste bulunamadı.");
}

void Course::startGrading() {
    if (status != CourseStatus::Open) {
        throw InvalidStatus("Not girişi yalnızca ders açık durumdayken başlatılabilir.");
    }

    double totalWeight = 0.0;
    for (Assessment* a : assessments) {
        totalWeight += a->getWeight();
    }

    if (totalWeight < 100.0 - 1e-9 || totalWeight > 100.0 + 1e-9) {
        throw InvalidWeight("Not girişini başlatmak için toplam ağırlık tam 100 olmalıdır.");
    }

    for (Enrollment& e : enrollments) {
        if (e.getScores().size() < assessments.size()) {
            Enrollment updated(e.getStudent(), static_cast<int>(assessments.size()));
            const vector<double>& oldScores = e.getScores();
            for (size_t i = 0; i < oldScores.size(); ++i) {
                updated.setScore(static_cast<int>(i), oldScores[i]);
            }
            e = updated;
        }
    }

    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    if (status != CourseStatus::Grading) {
        throw InvalidStatus("Notlar yalnızca ders notlandırma durumundayken girilebilir.");
    }
    if (index < 0 || index >= static_cast<int>(assessments.size())) {
        throw NotFound("Geçersiz değerlendirme indeksi.");
    }

    assessments[index]->validateScore(score);

    for (Enrollment& e : enrollments) {
        if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
            e.setScore(index, score);
            return;
        }
    }

    throw NotFound("Öğrenci bu derste bulunamadı.");
}

void Course::finalizeGrades() {
    if (status != CourseStatus::Grading) {
        throw InvalidStatus("Notlar yalnızca ders notlandırma durumundayken kesinleştirilebilir.");
    }
    if (policy == nullptr) {
        throw InvalidStatus("Notlandırma politikası tanımlanmamış.");
    }

    for (Enrollment& e : enrollments) {
        double avg = e.calculateAverage(assessments);

        bool passed = true;
        const vector<double>& scores = e.getScores();
        for (size_t i = 0; i < assessments.size(); ++i) {
            double score = (i < scores.size()) ? scores[i] : 0.0;
            if (!assessments[i]->isPassing(score)) {
                passed = false;
                break;
            }
        }

        e.setLetterGrade(policy->letterFor(avg, passed));
    }

    status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
    string statusStr = "Açık";
    if (status == CourseStatus::Grading) {
        statusStr = "Not Girişi";
    }
    else if (status == CourseStatus::Finalized) {
        statusStr = "Kesinleşti";
    }

    cout << "\n" << courseID << " " << name << " (" << statusStr << ")\n";
    cout << left << setw(8) << "No" << setw(18) << "Ad Soyad";
    for (Assessment* a : assessments) {
        cout << setw(10) << a->getName();
    }
    cout << setw(10) << "Ortalama" << "Harf\n";

    cout << fixed << setprecision(2);
    for (const Enrollment& e : enrollments) {
        Student* s = e.getStudent();
        cout << left << setw(8) << (s ? s->getID() : 0)
            << setw(18) << (s ? s->getName() : "-");

        const vector<double>& scores = e.getScores();
        for (size_t i = 0; i < assessments.size(); ++i) {
            double score = (i < scores.size()) ? scores[i] : 0.0;
            cout << setw(10) << score;
        }
        cout << setw(10) << e.getAverage() << e.getLetterGrade() << "\n";
    }
    cout.unsetf(ios::fixed);
}

void Course::printProperties() const {
    cout << courseID << " - " << name
        << " (" << credits << " kredi, Kontenjan: "
        << enrollments.size() << "/" << capacity << ")\n";
}