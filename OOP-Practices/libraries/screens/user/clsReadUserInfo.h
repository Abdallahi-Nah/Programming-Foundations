#pragma once
using namespace std;
#include <iostream>
#include "../../core/clsUser.h"

class clsReadUserInfo {
    public:
        static void ReadUserInfo(clsUser& User) {
            cout << "\nEnter FirstName: ";
            User.SetFirstName(clsInputValidate::readString());
            cout << "\nEnter LastName: ";
            User.SetLastName(clsInputValidate::readString());
            cout << "\nEnter Email: ";
            User.SetEmail(clsInputValidate::readString());
            cout << "\nEnter Phone: ";
            User.SetPhone(clsInputValidate::readString());
            cout << "\nEnter Password: ";
            User.SetPassword(clsInputValidate::readString());
            cout << "\nEnter Permissions: ";
            User.SetPermissions(_ReadUserPermissions());
        }

        static int _ReadUserPermissions() {
            int Permissions = 0;
            
            char Answer = 'n';


            cout << "\nDo you want to give full access? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                return -1;
            }

            cout << "\nDo you want to give access to : \n ";

            cout << "\nShow Client List? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pListClients;
            }

            cout << "\nAdd New Client? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pAddNewClient;
            }

            cout << "\nDelete Client? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pDeleteClient;
            }

            cout << "\nUpdate Client? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pUpdateClients;
            }

            cout << "\nFind Client? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pFindClient;
            }

            cout << "\nTransactions? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pTranactions;
            }

            cout << "\nManage Users? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pManageUsers;
            }

            cout << "\nShow Login Register? y/n? ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                Permissions += clsUser::enPermissions::pLoginRegister;
            }

            return Permissions;
        } 
};