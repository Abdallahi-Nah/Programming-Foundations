#pragma once
#include "../../core/clsLoginRegister.h"
#include <vector>
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "./clsLoginRegisterScreen.h"
#include <iomanip>
#include "../clsHeader.h"

class clsLoginRegisterScreen : public clsScreen {
    private:
        static void _PrintHeaderOfTheTable(vector<clsLoginRegister> vLoginRegisters) {
            cout << "\n\t\t\t\t\t(" << vLoginRegisters.size() << ") Reccord(s).";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

            cout << "| " << left << setw(30) << "Date / Time";
            cout << "| " << left << setw(20) << "UserName";
            cout << "| " << left << setw(12) << "Password";
            cout << "| " << left << setw(12) << "Permissions";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;
        }

        static void _PrintLoginRegistersRecordLineV2(clsLoginRegister LoginRegister) {
            cout << "| " << setw(30) << left << LoginRegister.GetDateTimeLog();
            cout << "| " << setw(20) << left << LoginRegister.GetUserName();
            cout << "| " << setw(12) << left << LoginRegister.GetPassword();
            cout << "| " << setw(12) << left << LoginRegister.GetPermissions();
        }

        static void _ShowLoginRegisters() {
            vector <clsLoginRegister> vLoginRegisters = clsUser::GetLoginRegisterUsersList();
            _PrintHeaderOfTheTable(vLoginRegisters);

            if(vLoginRegisters.size() == 0) {
                cout << "\t\t\t\tNo Login Registers Available In the System!";
            } else {
                for (clsLoginRegister LoginRegister : vLoginRegisters) {
                    _PrintLoginRegistersRecordLineV2(LoginRegister);
                    cout << endl;
                }
                cout << "\n_______________________________________________________";
                cout << "_________________________________________\n" << endl;
            }
        }

    public:
        static void LoginRegister() {
            system("clear");
            clsHeader::PrintHeader("Login Register", "Login Register Screen");
            _ShowLoginRegisters();
            _WaitForEnter();
        }
};