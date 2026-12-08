#pragma once
using namespace std;
#include <iostream>
#include <string>
#include <vector>
#include "./clsHeader.h"
#include "../core/clsUser.h"
#include "./clsMainScreen.h"
#include "../core/Global.h"


class clsLoginScreen {
    private:

        struct _UserCredentials {
            string Username = "";
            string Password = "";
        };

        static _UserCredentials _ReadUserCredentials() {
            _UserCredentials userCredentials;
            cout << "\n\t\t\tEnter Username: ";
            cin >> userCredentials.Username;
            cout << "\n\t\t\tEnter Password: ";
            cin >> userCredentials.Password;

            return userCredentials;
        }

        static bool _Login() {
            bool LoginFailed = false;
            short TrialsNumbers = 3;

            do {
                if(LoginFailed) {
                    TrialsNumbers--;
                    cout << "\n\t\t\t\t\t\t\033[1;31mInvalid Credentials!\n\033[0m";
                    cout << "\n\t\t\t\t\t\t\033[1;31mYou Have " << TrialsNumbers << " Trial(s) To Login\n\033[0m";
                }

                if (TrialsNumbers == 0) {
                    cout << "\n\t\t\t\t\t\t\033[1;31mYou are Locked After 3 Trials\n\n\033[0m";
                    return false;
                }

                _UserCredentials userCredentials = _ReadUserCredentials();
                CurrentUser = clsUser::Find(userCredentials.Username,
                userCredentials.Password);

                LoginFailed = CurrentUser.isEmpty();
            }while(LoginFailed);

            clsUser::LoginRegister(CurrentUser);

            clsMainScreen::ShowMainMenue();

            return true;
        }

    public:
        static bool ShowLoginScreen() {
            system("clear");
            clsHeader::PrintHeader("Login Screen", "Welcome To Login Screen");
            return _Login();
        }
};