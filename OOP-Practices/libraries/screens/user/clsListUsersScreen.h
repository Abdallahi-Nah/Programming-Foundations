#pragma once
using namespace std;
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../core/clsUser.h"
#include "../clsHeader.h"

class clsListUsersScreen : protected clsScreen {
    private:
        static void _PrintHeader(vector<clsUser> vUsers) {
            cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

            cout << "| " << left << setw(15) << "User Name";
            cout << "| " << left << setw(20) << "Full Name";
            cout << "| " << left << setw(12) << "Phone";
            cout << "| " << left << setw(20) << "Email";
            cout << "| " << left << setw(10) << "Permissions";
            
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;
        }

        static void _PrintUserRecordLine(clsUser User) {
            cout << "| " << setw(15) << left << User.GetUserName();
            cout << "| " << setw(20) << left << User.GetFullName();
            cout << "| " << setw(12) << left << User.GetPhone();
            cout << "| " << setw(20) << left << User.GetEmail();
            cout << "| " << setw(10) << left << User.GetPermissions();
        }

        static void _ShowUsersList() {
            vector<clsUser> vUsers = clsUser::GetUsersList();
            _PrintHeader(vUsers);

            if(vUsers.size() == 0) {
                cout << "\t\t\t\tNo Users Available In the System!";
            } else {
                for (clsUser User : vUsers) {
                    _PrintUserRecordLine(User);
                    cout << endl;
                }

                cout << "\n_______________________________________________________";
                cout << "_________________________________________\n" << endl;
            }
        }

    public: 
        static void ListUsersScreen() {
            system("clear");
            clsHeader::PrintHeader("Manage Users Screen", "List Users Screen");
            _ShowUsersList();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Manage Users Menue Screen...");
        }
};