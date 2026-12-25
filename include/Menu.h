#ifndef MENU_H
#define MENU_H

using namespace std;

class Menu {
public:
    virtual ~Menu() = default;
    virtual void show() = 0;
};

#endif