#pragma once
#include "./clsUserPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../lib/clsInputValidate.h"
#include "../../core/clsUser.h"
#include "../../lib/clsUtil.h"
#include "../clsHeader.h"

class clsDeleteUserScreen : protected clsScreen {
    private:
        static void _DeleteUser() {
            cout << "Please Enter Username: ";
            string Username = clsInputValidate::readString();

            while (!clsUser::isUserExist(Username)) {
                cout << "Username is Not Found, Choose another one: ";
                Username = clsInputValidate::readString();
            }

            clsUser User = clsUser::Find(Username);

            clsUserPrinter::PrintUser(User);
            string answer = "";

            cout << "\n\n\033[31mAre You Sure you want to delete this user y/n? \033[0m";
            cin >> answer;

            if(answer == "y" || answer == "Y") {
                User.DeleteUser();
                cout << "\n\nUser Deleted Successfully :-)\n";
                clsUserPrinter::PrintUser(User);
            }
        }

    public: 
        static void DeleteUserScreen() {
            system("clear");
            clsHeader::PrintHeader("User Screen", "Delete User Screen");          
            _DeleteUser();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Manage Users Menue Screen...");
        }
};