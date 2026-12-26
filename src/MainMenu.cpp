// Yazan: Mehmet Akif Ağlık
// Tarih: 26.12.2026
// Açıklama: MainMenu classının fonksiyon tanımlamaları

#include "MainMenu.h"
#include "Department.h"
#include "User.h"
#include "Course.h"
#include <iostream>
#include <string>

using namespace std;

MainMenu::MainMenu(Department& d) : dept(d) {}

void MainMenu::show() {
    int choice = 0;

    while (choice != 3) {
        cout << "\nAna Menü\n";
        cout << "1. Giriş yap\n";
        cout << "2. Dersleri listele\n";
        cout << "3. Çıkış\n";
        cout << "Seçiminiz: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Geçersiz giriş, lütfen bir sayı girin.\n";
            continue;
        }

        switch (choice) {
        case 1: {
            string username, password;
            cout << "\nKullanıcı adını giriniz: ";
            cin >> username;
            cout << "Şifreyi giriniz: ";
            cin >> password;

            User* user = dept.login(username, password);
            if (user != nullptr) {
                string roleLabel = (user->getRole() == "Student") ? "Öğrenci" : "Öğretim Elemanı";
                cout << "Hoş geldiniz, " << user->getName() << " (" << roleLabel << ")\n";
                user->showMenu(dept);
            }
            else {
                cout << "Hatalı kullanıcı adı veya şifre.\n";
            }
            break;
        }
        case 2:
            for (Course* c : dept.getCourses()) {
                c->printProperties();
            }
            break;
        case 3:
            cout << "Sistemden çıkılıyor...\n";
            break;
        default:
            cout << "Geçersiz seçim, tekrar deneyin.\n";
            break;
        }
    }
}