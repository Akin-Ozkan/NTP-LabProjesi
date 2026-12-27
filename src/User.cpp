// created by Kerem on 12/27/2026
// User sinifi fonksiyonlari

#include "User.h"

using namespace std;

User::User(int userID, string name, string username, string password) {
    this->userID = userID;
    this->name = name;
    this->username = username;
    this->password = password;
}

int User::getID() const {
    return userID;
}

string User::getName() const {
    return name;
}

// giris bilgilerini kontrol eder
bool User::checkAccount(string username, string password) const {
    if (this->username == username && this->password == password) {
        return true;
    }
    return false;
}