// Yazan: Mehmet Akif Ağlık
// Tarih: 29.12.2026
// Açıklama: Program başlangıcı, sinyal korumaları ve ana menü çalıştırıcısı

#include "Department.h"
#include "MainMenu.h"
#include "Instructor.h"
#include "Student.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

#include <clocale>
#include <csignal>
#include <iostream>
#include <string>

#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

namespace {
#if defined(__unix__) || defined(__APPLE__)
void handleSigTstp(int) {
    static constexpr const char msg[] = "\nDuraklatma devre dışı. Çıkmak için 3'ü seçin.\n";
    (void)!::write(STDERR_FILENO, msg, sizeof(msg) - 1);
}

void installSignalGuards() {
    struct sigaction sa {};
    sa.sa_handler = handleSigTstp;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGTSTP, &sa, nullptr);
}
#else
void installSignalGuards() {}
#endif
} // namespace

int main() {
    setlocale(LC_CTYPE, ".UTF-8");
    installSignalGuards();

    Department dept("Bilgisayar Mühendisliği");

    // Örnek öğretim elemanları
    Instructor* inst1 = new Instructor(2001, "Prof. Dr. Ahmet Yılmaz", "ayilmaz", "12345", "Prof. Dr.");
    Instructor* inst2 = new Instructor(2002, "Dr. Öğr. Üyesi Zeynep Arslan", "zarslan", "12345", "Dr. Öğr. Üyesi");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // Örnek öğrenciler
    dept.addUser(new Student(1001, "Ali Kaya", "akaya", "12345", 30));
    dept.addUser(new Student(1002, "Ayşe Demir", "ademir", "12345", 30));
    dept.addUser(new Student(1003, "Mehmet Şahin", "msahin", "12345", 30));
    dept.addUser(new Student(1004, "Elif Çelik", "ecelik", "12345", 30));
    dept.addUser(new Student(1005, "Can Öztürk", "cozturk", "12345", 30));

    // Örnek dersler
    Course* c101 = new Course(101, "Nesne Tabanlı Programlama I", 4, 30, inst1);
    c101->setPolicy(new LetterGrading());
    c101->addAssessment(new Exam("Vize", 30.0, 0.0));
    c101->addAssessment(new Homework("Ödev", 20.0, 10.0));
    c101->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c101);

    Course* c102 = new Course(102, "Veri Yapıları", 4, 30, inst1);
    c102->setPolicy(new LetterGrading());
    c102->addAssessment(new Exam("Vize", 30.0, 0.0));
    c102->addAssessment(new Project("Proje", 30.0, 10.0));
    c102->addAssessment(new Exam("Final", 40.0, 40.0));
    dept.addCourse(c102);

    Course* c103 = new Course(103, "Ayrık Matematik", 3, 25, inst2);
    c103->setPolicy(new LetterGrading());
    c103->addAssessment(new Exam("Vize", 40.0, 0.0));
    c103->addAssessment(new Homework("Ödev", 10.0, 20.0));
    c103->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c103);

    Course* c104 = new Course(104, "Bilgisayar Mühendisliğine Giriş", 2, 40, inst2);
    c104->setPolicy(new PassFailGrading());
    c104->addAssessment(new Homework("Rapor", 20.0, 10.0));
    c104->addAssessment(new Project("Sunum", 30.0, 10.0));
    c104->addAssessment(new Exam("Final", 50.0, 35.0));
    dept.addCourse(c104);

    MainMenu menu(dept);
    menu.show();

    return 0;
}