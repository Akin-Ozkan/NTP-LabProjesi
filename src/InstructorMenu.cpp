#include "InstructorMenu.h"
#include "SearchUtil.h"
#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "ClearScreen.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

namespace {
bool readInt(const char* prompt, int& out) {
    cout << prompt;
    if (!(cin >> out)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Geçersiz giriş.\n";
        return false;
    }
    return true;
}

bool readDouble(const char* prompt, double& out) {
    cout << prompt;
    if (!(cin >> out)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Geçersiz giriş.\n";
        return false;
    }
    return true;
}

void pauseForUser() {
    cout << "Devam etmek için Enter'a basın...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
} // namespace

void InstructorMenu::run(Department& dept, Instructor& instructor) {
    int choice = -1;
    while (choice != 8) {
        clearScreen();
        cout << "\nÖğretim Elemanı Menüsü\n";
        cout << "1. Derslerimi göster\n";
        cout << "2. Değerlendirme ekle\n";
        cout << "3. Notlandırma politikasını değiştir\n";
        cout << "4. Not girişini başlat\n";
        cout << "5. Not gir\n";
        cout << "6. Notları kesinleştir\n";
        cout << "7. Not listesini göster\n";
        cout << "8. Oturumu kapat\n";
        cout << "Seçiminiz: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            vector<Course*> owned = SearchUtil::findCoursesByInstructor(dept, &instructor);
            for (Course* c : owned) {
                if (c != nullptr) {
                    c->printProperties();
                }
            }
            pauseForUser();
        }
        else if (choice == 2) {
            int courseID;
            if (!readInt("Ders kimliği: ", courseID)) {
                pauseForUser();
                continue;
            }
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                int type = 0;
                string title;
                double weight = 0.0;
                if (!readInt("Tür (1: Sınav, 2: Ödev, 3: Proje): ", type)) {
                    pauseForUser();
                    continue;
                }
                cout << "Başlık: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, title);
                if (!readDouble("Ağırlık (0-100): ", weight)) {
                    pauseForUser();
                    continue;
                }

                Assessment* assessment = nullptr;
                try {
                    if (type == 1) {
                        double minScore = 0.0;
                        if (!readDouble("Geçme notu: ", minScore)) {
                            pauseForUser();
                            continue;
                        }
                        assessment = new Exam(title, weight, minScore);
                    } else if (type == 2) {
                        double maxScore = 0.0;
                        if (!readDouble("En yüksek puan: ", maxScore)) {
                            pauseForUser();
                            continue;
                        }
                        assessment = new Homework(title, weight, maxScore);
                    } else if (type == 3) {
                        double bonusLimit = 0.0;
                        if (!readDouble("Bonus limiti: ", bonusLimit)) {
                            pauseForUser();
                            continue;
                        }
                        assessment = new Project(title, weight, bonusLimit);
                    } else {
                        cout << "Geçersiz değerlendirme türü.\n";
                        pauseForUser();
                        continue;
                    }

                    c->addAssessment(assessment);
                    cout << "Değerlendirme eklendi.\n";
                }
                catch (const exception& e) {
                    delete assessment;
                    cout << "Hata: " << e.what() << "\n";
                }
            } else {
                cout << "Ders bulunamadı veya yetkiniz yok.\n";
            }
            pauseForUser();
        }
        else if (choice == 3) {
            int courseID;
            if (!readInt("Ders kimliği: ", courseID)) {
                pauseForUser();
                continue;
            }
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                int policyType = 0;
                if (!readInt("Politika (1: Harf Notu, 2: Geçti/Kaldı): ", policyType)) {
                    pauseForUser();
                    continue;
                }

                GradingPolicy* policy = nullptr;
                try {
                    if (policyType == 1) {
                        policy = new LetterGrading();
                    } else if (policyType == 2) {
                        policy = new PassFailGrading();
                    } else {
                        cout << "Geçersiz politika seçimi.\n";
                        pauseForUser();
                        continue;
                    }

                    c->setPolicy(policy);
                    cout << "Notlandırma politikası güncellendi.\n";
                }
                catch (const exception& e) {
                    delete policy;
                    cout << "Hata: " << e.what() << "\n";
                }
            } else {
                cout << "Ders bulunamadı veya yetkiniz yok.\n";
            }
            pauseForUser();
        }
        else if (choice == 4) {
            int courseID;
            if (!readInt("Ders kimliği: ", courseID)) {
                pauseForUser();
                continue;
            }
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                try {
                    c->startGrading();
                }
                catch (const exception& e) {
                    cout << "Hata: " << e.what() << "\n";
                }
            } else {
                cout << "Ders bulunamadı veya yetkiniz yok.\n";
            }
            pauseForUser();
        }
        else if (choice == 5) {
            int courseID, studentID, index;
            double score;
            if (!readInt("Ders kimliği: ", courseID)) {
                pauseForUser();
                continue;
            }
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                if (!readInt("Öğrenci no: ", studentID) ||
                    !readInt("Değerlendirme indeksi: ", index) ||
                    !readDouble("Not: ", score)) {
                    pauseForUser();
                    continue;
                }
                try {
                    c->enterScore(studentID, index, score);
                }
                catch (const exception& e) {
                    cout << "Hata: " << e.what() << "\n";
                }
            } else {
                cout << "Ders bulunamadı veya yetkiniz yok.\n";
            }
            pauseForUser();
        }
        else if (choice == 6) {
            int courseID;
            if (!readInt("Ders kimliği: ", courseID)) {
                pauseForUser();
                continue;
            }
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                try {
                    c->finalizeGrades();
                }
                catch (const exception& e) {
                    cout << "Hata: " << e.what() << "\n";
                }
            } else {
                cout << "Ders bulunamadı veya yetkiniz yok.\n";
            }
            pauseForUser();
        }
        else if (choice == 7) {
            int courseID;
            if (!readInt("Ders kimliği: ", courseID)) {
                pauseForUser();
                continue;
            }
            Course* c = SearchUtil::findOwnedCourse(dept, &instructor, courseID);
            if (c != nullptr) {
                try {
                    c->printGradeList();
                }
                catch (const exception& e) {
                    cout << "Hata: " << e.what() << "\n";
                }
            } else {
                cout << "Ders bulunamadı veya yetkiniz yok.\n";
            }
            pauseForUser();
        }
        else if (choice != 8) {
            cout << "Geçersiz seçim.\n";
            pauseForUser();
        }
    }
}