// created by Kerem on 12/24/2026
// ogrencinin ozel bilgileriyle birlikte kredisini de ceken header

#ifndef PROJE_STUDENT_H
#define PROJE_STUDENT_H

#include "User.h"

class Student: public User{
private:
int maxCredits;
public:
Student(int userID,std::string name,std::string username,std::string password,int maxCredits);
int getMaxCredits() const;
virtual std::string getRole() const override;
virtual void showMenu(Department& dept) override;
virtual void printProperties() const override;

};

#endif