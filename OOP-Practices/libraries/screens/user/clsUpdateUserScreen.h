#pragma once
#include "./clsUserPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../lib/clsInputValidate.h"
#include "../../core/clsUser.h"
#include "../../lib/clsUtil.h"
#include "./clsReadUserInfo.h"
#include "../clsHeader.h"

class clsUpdateUserScreen : protected clsScreen {
    private:
        static void _UpdateUser() {
            cout << "Please Enter The Username: ";
            string Username = clsInputValidate::readString();

            while (!clsUser::isUserExist(Username)) {
                cout << "Username is Not Found, Choose another one: ";
                Username = clsInputValidate::readString();
            }

            clsUser User = clsUser::Find(Username);
            clsUserPrinter::PrintUser(User);

            cout << "\n\nUpdate User Info:\n\n";
            cout << "----------------------------------------\n";
            clsReadUserInfo::ReadUserInfo(User);

            clsUser::enSaveResults enSaveResults;

            enSaveResults = User.Save();

            switch (enSaveResults) {
                case clsUser::enSaveResults::enSucceeded: {
                    cout << "\nUser Updated Successfully :-)\n";
                    clsUserPrinter::PrintUser(User);
                    break;
                }
                case clsUser::enSaveResults::enFailedEmptyObject: {
                    cout << "\nError User Was Not Saved, Because It's Empty\n";
                    break;
                }

            }    
        }
        
    public: 
        static void UpdateUserScreen() {
            system("clear");
            clsHeader::PrintHeader("User Screen", "Update User Screen");
            _UpdateUser();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Manage Users Menue Screen...");
        }
};