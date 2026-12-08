#pragma once
#include <iostream>
#include "../../core/clsUser.h"
using namespace std;

class clsUserPrinter {
public:
    static void PrintUser(clsUser User) {
        cout << "\nUser Card:";
        cout << "\n----------------------------------------";
        cout << "\nUsername       :    " << User.GetUserName();
        cout << "\nFirstName      :    " << User.GetFirstName();
        cout << "\nLastName       :    " << User.GetLastName();
        cout << "\nFullName       :    " << User.GetFullName();
        cout << "\nEmail          :    " << User.GetEmail();
        cout << "\nPhone          :    " << User.GetPhone();
        cout << "\nPermissions    :    " << User.GetPermissions();
        cout << "\n----------------------------------------";
    }

};
