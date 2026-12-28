#ifndef CLEAR_SCREEN_H
#define CLEAR_SCREEN_H

#include <cstdlib>
#include <iostream>

inline void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H" << std::flush;
#endif
}

#endif