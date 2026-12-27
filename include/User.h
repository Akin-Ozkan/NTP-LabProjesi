// created by Kerem on 12/24/2026
//Kullanici bilgilerini alan ve kontrol yapip menuyu gosteren header

#ifndef PROJE_USER_H
#define PROJE_USER_H

#include <string>

class Department;

class User{
protected:
int userID;
std::string name;
std::string username;
std::string password;
public:
User(int userID,std::string name,std::string username,std::string password);
int getID() const;
std::string getName() const;
bool checkAccount(std::string username,std::string password) const;
virtual std::string getRole() const = 0;
virtual void showMenu(Department& dept)=0;
virtual void printProperties() const = 0;
virtual ~User(){}

};


#endif