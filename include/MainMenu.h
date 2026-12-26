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
