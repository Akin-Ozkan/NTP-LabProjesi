// Yazan: Mehmet Akif Ağlık
// Tarih: 27.12.2026
// Açıklama: Ders Kayıt ve Not Sistemi için örnek verilerle çalıştırma

#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "MainMenu.h"
#include <iostream>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_CTYPE, ".UTF-8");

    Department dept("Bilgisayar Mühendisliği");

    GradingPolicy* letterPolicy = new LetterGrading();
    GradingPolicy* passFailPolicy = new PassFailGrading();

    Instructor* inst1 = new Instructor(2001, "Ahmet Yılmaz", "ayilmaz", "12345", "Prof. Dr.");
    Instructor* inst2 = new Instructor(2002, "Zeynep Arslan", "zarslan", "12345", "Dr. Öğr. Üyesi");

    dept.addUser(inst1);
    dept.addUser(inst2);

    Student* stu1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* stu2 = new Student(1002, "Ayşe Demir", "ademir", "12345", 30);
    Student* stu3 = new Student(1003, "Mehmet Şahin", "msahin", "12345", 30);
    Student* stu4 = new Student(1004, "Elif Çelik", "ecelik", "12345", 30);
    Student* stu5 = new Student(1005, "Can Öztürk", "cozturk", "12345", 30);

    dept.addUser(stu1);
    dept.addUser(stu2);
    dept.addUser(stu3);
    dept.addUser(stu4);
    dept.addUser(stu5);

    Course* c101 = new Course(101, "Nesne Tabanlı Programlama I", 4, 30, inst1, letterPolicy);
    c101->addAssessment(new Exam("Vize", 30.0, 0.0));
    c101->addAssessment(new Homework("Ödev", 20.0, 10.0));
    c101->addAssessment(new Exam("Final", 50.0, 40.0));

    Course* c102 = new Course(102, "Veri Yapıları", 4, 30, inst1, letterPolicy);
    c102->addAssessment(new Exam("Vize", 30.0, 0.0));
    c102->addAssessment(new Project("Proje", 30.0, 10.0));
    c102->addAssessment(new Exam("Final", 40.0, 40.0));

    Course* c103 = new Course(103, "Ayrık Matematik", 3, 25, inst2, letterPolicy);
    c103->addAssessment(new Exam("Vize", 40.0, 0.0));
    c103->addAssessment(new Homework("Ödev", 10.0, 20.0));
    c103->addAssessment(new Exam("Final", 50.0, 40.0));

    Course* c104 = new Course(104, "Bilgisayar Mühendisliğine Giriş", 2, 40, inst2, passFailPolicy);
    c104->addAssessment(new Homework("Rapor", 20.0, 10.0));
    c104->addAssessment(new Project("Sunum", 30.0, 10.0));
    c104->addAssessment(new Exam("Final", 50.0, 35.0));

    dept.addCourse(c101);
    dept.addCourse(c102);
    dept.addCourse(c103);
    dept.addCourse(c104);

    try {
        dept.enroll(stu1, 101);
        dept.enroll(stu2, 101);
        dept.enroll(stu3, 102);
        dept.enroll(stu4, 103);
        dept.enroll(stu5, 104);
    }
    catch (const exception& e) {
        cout << "Örnek kayıt hatası: " << e.what() << "\n";
    }

    MainMenu menu(dept);
    menu.show();

    delete letterPolicy;
    delete passFailPolicy;

    return 0;
}