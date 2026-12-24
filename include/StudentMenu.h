// created by Kerem on 12/24/2026
//ogrencinin giris yaptiginda etkilesime gececegi menu bilgileriyle

#ifndef PROJE_STUDENTMENU_H
#define PROJE_STUDENTMENU_H

#include "Menu.h" // 4. uyenin fonksiyonlar lazim
#include "Student.h"

class Department;

class StudentMenu : public Menu //ayni sekil bundada
{
private:
Department& department;
Student& currentStudent;
void listCourses();
void enrollCourses();
void dropCourses();
void viewGrades();
public:
StudentMenu(Department&,Student&);
void show();








};

#endif