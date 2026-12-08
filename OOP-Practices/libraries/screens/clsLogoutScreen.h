#pragma once
using namespace std;
#include <iostream>
#include "./clsScreen.h"
#include "../core/Global.h"
#include "../core/clsUser.h"

class clsLogoutScreen : public clsScreen {
    private:
        static void _Logout() {
            CurrentUser = clsUser::Find("", "");
        }

    public:
        static void LogoutScreen() {
            system("clear");
            _Logout();
        }
};