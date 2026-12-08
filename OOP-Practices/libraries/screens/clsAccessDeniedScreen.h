#pragma once
using namespace std;
#include <iostream>
#include "./clsScreen.h"

class clsAccessDeniedScreen : protected clsScreen {
    public:
        static void AccessDenied() {
            system("clear");
            cout << "\n\t\t\t\t\033[1;31mAccess Denied, Please Contact Your Admin.\n\033[0m";
            clsScreen::_WaitForEnter();
        }
};