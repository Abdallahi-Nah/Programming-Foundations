#pragma once
#include "./clsUserPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../lib/clsInputValidate.h"
#include "../../core/clsUser.h"
#include "./clsReadUserInfo.h"
#include "../../lib/clsUtil.h"
#include "../clsHeader.h"

class clsAddNewUserScreen : protected clsScreen {
    private:
        static void _AddNewUser() {
            cout << "Please Enter Username: ";
            string Username = clsInputValidate::readString();

            while (clsUser::isUserExist(Username)) {
                cout << "Username Exist, Choose another one: ";
                Username = clsInputValidate::readString();
            }

            clsUser NewUser = clsUser::GetAddNewUserObject(Username);

            clsReadUserInfo::ReadUserInfo(NewUser);

            clsUser::enSaveResults enResults;

            enResults = NewUser.Save();

            switch (enResults) {
                case clsUser::enSaveResults::enSucceeded: {
                    cout << "\nUser Added Successfully :-)\n";
                    clsUserPrinter::PrintUser(NewUser);
                    break;
                }
                case clsUser::enSaveResults::enFailedEmptyObject: {
                    cout << "\nError User Was Not Saved, Because It's Empty\n";
                    break;
                }

                case clsUser::enSaveResults::enFailedUserNameExist: {
                    cout << "\nUser Not Added, Because The Username Already Exist\n";
                    break;
                }
            }
        }

    public: 
        static void AddNewUserScreen() {
            system("clear");
            clsHeader::PrintHeader("User Screen", "Add New User Screen");
            _AddNewUser();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Manage Users Menue Screen...");
        }
};