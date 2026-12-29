// created by Kerem on 12/27/2026
// Öğrenci menüsü işlemleri

#include "StudentMenu.h"
#include "Department.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Exceptions.h"
#include "ClearScreen.h"
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

namespace {
void pauseForUser() {
    cout << "Devam etmek için Enter'a basın...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
} // namespace

StudentMenu::StudentMenu(Department& dept, Student& student)
    : department(dept), currentStudent(student) {
}

void StudentMenu::show() {
    int choice = 0;

    while (choice != 5) {
        clearScreen();
        cout << "\n--- Öğrenci Menüsü ---" << endl;
        cout << "1. Dersleri listele" << endl;
        cout << "2. Derse kaydol" << endl;
        cout << "3. Dersi bırak" << endl;
        cout << "4. Derslerimi ve notlarımı göster" << endl;
        cout << "5. Oturumu kapat" << endl;
        cout << "Seçiminiz: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                listCourses();
                pauseForUser();
                break;
            case 2:
                enrollCourses();
                pauseForUser();
                break;
            case 3:
                dropCourses();
                pauseForUser();
                break;
            case 4:
                viewGrades();
                pauseForUser();
                break;
            case 5:
                cout << "Çıkış yapıldı." << endl;
                break;
            default:
                cout << "Geçersiz seçim." << endl;
                pauseForUser();
                break;
        }
    }
}

void StudentMenu::listCourses() {
    vector<Course*> courses = department.getCourses();

    if (courses.empty()) {
        cout << "Açık ders yok." << endl;
        return;
    }

    cout << "\n--- Dersler ---" << endl;
    for (size_t i = 0; i < courses.size(); i++) {
        if (courses[i] != nullptr) {
            courses[i]->printProperties();
        }
    }
}

// öğrenciyi seçilen derse kaydeder
void StudentMenu::enrollCourses() {
    int courseID;
    cout << "Ders kimliği: ";
    if (!(cin >> courseID)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Geçersiz ders kimliği." << endl;
        return;
    }

    try {
        department.enroll(&currentStudent, courseID);
        Course* c = department.findCourse(courseID);
        if (c == nullptr) {
            cout << "Ders bulunamadı." << endl;
            return;
        }

        cout << c->getID() << " kodlu derse (" << c->getCredits() << " kredi) kaydoldunuz." << endl;
        cout << "Toplam kredi: " << department.totalCredits(currentStudent.getID())
             << "/" << currentStudent.getMaxCredits() << endl;
    }
    catch (const exception& e) {
        cout << "Hata: " << e.what() << endl;
    }
}

// öğrencinin seçilen dersi bırakmasını sağlar
void StudentMenu::dropCourses() {
    int courseID;
    cout << "Bırakılacak ders kimliği: ";
    if (!(cin >> courseID)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Geçersiz ders kimliği." << endl;
        return;
    }

    try {
        Course* c = department.findCourse(courseID);
        if (c == nullptr) {
            cout << "Ders bulunamadı." << endl;
            return;
        }

        c->drop(currentStudent.getID());
        cout << courseID << " kodlu dersi bıraktınız." << endl;
        cout << "Toplam kredi: " << department.totalCredits(currentStudent.getID())
             << "/" << currentStudent.getMaxCredits() << endl;
    }
    catch (const exception& e) {
        cout << "Hata: " << e.what() << endl;
    }
}

// kayıtlı dersleri ve not durumunu gösterir
void StudentMenu::viewGrades() {
    vector<Course*> courses = department.getCourses();
    bool found = false;

    cout << "\n--- Derslerim ve Notlarım ---" << endl;
    for (size_t i = 0; i < courses.size(); i++) {
        if (courses[i] != nullptr && courses[i]->hasStudent(currentStudent.getID())) {
            found = true;
            courses[i]->printProperties();
            cout << "Durum: " << getCourseStatus(courses[i]->getStatus()) << endl;

            if (courses[i]->getStatus() != CourseStatus::Open) {
                courses[i]->printGradeList();
            } else {
                cout << "Not girişi henüz başlamadı." << endl;
            }
            cout << "-----------------------------" << endl;
        }
    }

    if (!found) {
        cout << "Kayıtlı ders yok." << endl;
    } else {
        cout << "Toplam kredi: " << department.totalCredits(currentStudent.getID())
             << "/" << currentStudent.getMaxCredits() << endl;
    }
}