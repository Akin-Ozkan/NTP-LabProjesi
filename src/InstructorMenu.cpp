#include "InstructorMenu.h"
#include "SearchUtil.h"
#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

void InstructorMenu::run(Department& dept, Instructor& instructor) {
    int choice = -1;
    while (choice != 8) {
        cout << "\nOgretim Elemani Menusu\n";
        cout << "1. Derslerimi goster\n";
        cout << "2. Degerlendirme ekle\n";
        cout << "3. Notlandirma politikasini degistir\n";
        cout << "4. Not girisini baslat\n";
        cout << "5. Not gir\n";
        cout << "6. Notlari kesinlestir\n";
        cout << "7. Not listesini goster\n";
        cout << "8. Oturumu kapat\n";
        cout << "Seciminiz: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            vector<Course*> owned = SearchUtil::findCoursesByInstructor(dept, &instructor);
            for (Course* c : owned) {
                c->printProperties();
            }
        }
        else if (choice == 2) {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                cout << "Degerlendirme ekleme islemi\n";
            }
        }
        else if (choice == 3) {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                cout << "Politika degistirme islemi\n";
            }
        }
        else if (choice == 4) {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                c->startGrading();
            }
        }
        else if (choice == 5) {
            int courseID, studentID, index;
            double score;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                cout << "Ogrenci no: ";
                cin >> studentID;
                cout << "Degerlendirme indeksi: ";
                cin >> index;
                cout << "Not: ";
                cin >> score;
                c->enterScore(studentID, index, score);
            }
        }
        else if (choice == 6) {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                c->finalizeGrades();
            }
        }
        else if (choice == 7) {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                c->printGradeList();
            }
        }
    }
}