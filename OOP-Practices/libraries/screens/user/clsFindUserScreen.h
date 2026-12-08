#pragma once
#include "./clsUserPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../core/clsUser.h"
#include "../clsHeader.h"
#include "../../lib/clsInputValidate.h"
#include "../../lib/clsUtil.h"
#include <string>

class clsFindUserScreen : protected clsScreen {
    private:
        static void _FindUser() {
            string Username = clsInputValidate::readString(
                "Please enter the Username: ");
            clsUser User = clsUser::Find(Username);
            if(!User.isEmpty()) {
                clsUserPrinter::PrintUser(User);
            } else {
                cout << "\nThe User With Username (" << Username << ") Is Not Found";
            }
        }

    public: 
        static void FindUserScreen() {
            system("clear");
            clsHeader::PrintHeader("User Screen", "Find User Screen");\
            _FindUser();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Manage Users Menue Screen...");
        }
};