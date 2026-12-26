// Yazan: Mehmet Akif Ağlık
// Tarih: 24.12.2026
// Açıklama: Kullanıcı girişi ve menü yönlendirmesi için class

#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "Menu.h"

#include "Department.h"

class MainMenu : public Menu {
    Department& dept;

public:
    explicit MainMenu(Department& dept);
    void show();
};

#endif
