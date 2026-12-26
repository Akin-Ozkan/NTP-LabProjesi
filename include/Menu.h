// Yazan: Mehmet Akif Ağlık
// Tarih: 24.12.2026
// Açıklama: Menüler için ortak virtual class

#ifndef MENU_H
#define MENU_H

using namespace std;

class Menu {
public:
    virtual ~Menu() = default;
    virtual void show() = 0;
};

#endif