#pragma once
#include "./clsUpdateUserScreen.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../clsHeader.h"
#include "./clsListUsersScreen.h"
#include "./clsAddNewUserScreen.h"
#include "./clsDeleteUserScreen.h"
#include "./clsUpdateUserScreen.h"
#include "./clsFindUserScreen.h"

class clsManageUsersScreen : public clsScreen {
    private:
        static void _ShowManageUsersMenueOptions() {
            system("clear");
            clsHeader::PrintHeader("Manage Users Screen", 
            "Manage Users Menue");
            cout << "\t\t\t\t[1] List Users.\n";
            cout << "\t\t\t\t[2] Add New User.\n";
            cout << "\t\t\t\t[3] Delete User.\n";
            cout << "\t\t\t\t[4] Update User.\n";
            cout << "\t\t\t\t[5] Find User.\n";
            cout << "\t\t\t\t[6] Main Menue.\n";
            cout << "\t\t\t==========================================================\n";
        }

        static short _ReadManageUsersMenueChoice() {
            short YourChoice;
            cout << "\t\t\tChoose What do you want to do? [From 1 To 6]: ";
            cin >> YourChoice;
            while (YourChoice < 1 || YourChoice > 6) {
                cout << "\t\t\tWrong Choice, Please Choose What do you want to do? [From 1 To 6]: ";
                cin >> YourChoice;
            }
            return YourChoice;
        }

        static void _PerformManageUsersMenueChoice(short YourChoice) {
            switch (YourChoice) {
                case 1: {
                    clsListUsersScreen::ListUsersScreen();
                    break;
                }
                case 2: {
                    clsAddNewUserScreen::AddNewUserScreen();
                    break;
                }
                case 3: {
                    clsDeleteUserScreen::DeleteUserScreen();
                    break;
                }
                case 4: {
                    clsUpdateUserScreen::UpdateUserScreen();
                    break;
                }
                case 5: {
                    clsFindUserScreen::FindUserScreen();
                    break;
                }
                case 6: {
                    break;
                }
            }
        }

        static void _PrintManageUsersMenueContent() {
            _ShowManageUsersMenueOptions();
            _PerformManageUsersMenueChoice(_ReadManageUsersMenueChoice());
        }

        static void _ManageUsersMenue() {
            short Choice;
            do {
                _ShowManageUsersMenueOptions();
                Choice = _ReadManageUsersMenueChoice();
                _PerformManageUsersMenueChoice(Choice);
            } while (Choice != 6);
        }

    public:
        static void ManageUsersScreen() {
            system("clear");
            
            _ManageUsersMenue();
        }
};