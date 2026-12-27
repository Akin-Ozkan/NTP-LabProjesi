// created by Kerem on 12/27/2026
// Ogrenci menusu islemleri

#include "StudentMenu.h"
#include "Department.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Exceptions.h"
#include <iostream>
#include <vector>

using namespace std;

StudentMenu::StudentMenu(Department& dept, Student& student)
    : department(dept), currentStudent(student) {
}

void StudentMenu::show() {
    int choice = 0;

    while (choice != 5) {
        cout << "\n--- Ogrenci Menusu ---" << endl;
        cout << "1. Dersleri listele" << endl;
        cout << "2. Derse kaydol" << endl;
        cout << "3. Dersi birak" << endl;
        cout << "4. Derslerimi ve notlarimi goster" << endl;
        cout << "5. Oturumu kapat" << endl;
        cout << "Seciminiz: ";
        cin >> choice;

        switch (choice) {
            case 1:
                listCourses();
                break;
            case 2:
                enrollCourses();
                break;
            case 3:
                dropCourses();
                break;
            case 4:
                viewGrades();
                break;
            case 5:
                cout << "Cikis yapildi." << endl;
                break;
            default:
                cout << "Gecersiz secim." << endl;
                break;
        }
    }
}

void StudentMenu::listCourses() {
    vector<Course*> courses = department.getCourses();

    if (courses.empty()) {
        cout << "Acik ders yok." << endl;
        return;
    }

    cout << "\n--- Dersler ---" << endl;
    for (int i = 0; i < courses.size(); i++) {
        courses[i]->printProperties();
    }
}

// ogrenciyi secilen derse kaydeder
void StudentMenu::enrollCourses() {
    int courseID;
    cout << "Ders kimligi: ";
    cin >> courseID;

    try {
        department.enroll(&currentStudent, courseID);
        Course* c = department.findCourse(courseID);

        cout << c->getID() << " kodlu derse (" << c->getCredits() << " kredi) kaydoldunuz." << endl;
        cout << "Toplam kredi: " << department.totalCredits(currentStudent.getID())
             << "/" << currentStudent.getMaxCredits() << endl;
    }
    catch (const exception& e) {
        cout << "Hata: " << e.what() << endl;
    }
}

// ogrencinin secilen dersi birakmasini saglar
void StudentMenu::dropCourses() {
    int courseID;
    cout << "Birakilacak ders kimligi: ";
    cin >> courseID;

    try {
        Course* c = department.findCourse(courseID);
        if (c == nullptr) {
            cout << "Ders bulunamadi." << endl;
            return;
        }

        c->drop(currentStudent.getID());
        cout << courseID << " kodlu dersi biraktiniz." << endl;
        cout << "Toplam kredi: " << department.totalCredits(currentStudent.getID())
             << "/" << currentStudent.getMaxCredits() << endl;
    }
    catch (const exception& e) {
        cout << "Hata: " << e.what() << endl;
    }
}

// kayitli dersleri ve not durumunu gosterir
void StudentMenu::viewGrades() {
    vector<Course*> courses = department.getCourses();
    bool found = false;

    cout << "\n--- Derslerim ve Notlarim ---" << endl;
    for (int i = 0; i < courses.size(); i++) {
        if (courses[i]->hasStudent(currentStudent.getID())) {
            found = true;
            courses[i]->printProperties();
            cout << "Durum: " << getCourseStatus(courses[i]->getStatus()) << endl;

            if (courses[i]->getStatus() != CourseStatus::Open) {
                courses[i]->printGradeList();
            } else {
                cout << "Not girisi henuz baslamadi." << endl;
            }
            cout << "-----------------------------" << endl;
        }
    }

    if (!found) {
        cout << "Kayitli ders yok." << endl;
    } else {
        cout << "Toplam kredi: " << department.totalCredits(currentStudent.getID())
             << "/" << currentStudent.getMaxCredits() << endl;
    }
}