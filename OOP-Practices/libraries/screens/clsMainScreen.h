#pragma once
#include "../core/clsUser.h"
using namespace std;
#include <iostream>
#include <cstdlib>
#include "./client/clsClientListScreen.h"
#include "./client/clsAddNewClientScreen.h"
#include "./client/clsDeleteClientScreen.h"
#include "./client/clsUpdateClientInfoScreen.h"
#include "./client/clsFindClientScreen.h"
#include "./transactions/clsTransactionsScreen.h"
#include "./user/clsManageUsersScreen.h"
#include "./clsLogoutScreen.h"
#include "./clsHeader.h"
#include "../core/Global.h"
#include "./clsAccessDeniedScreen.h"
#include "./user/clsLoginRegisterScreen.h"
#include "./currencies/clsCurrencyExchangeScreen.h"

class clsMainScreen {
    private:

        static void _ShowMainMenueOptions() {
            system("clear");
            clsHeader::PrintHeader("Main Screen");
            cout << "\t\t\t\t[1]  Show Client List.\n";
            cout << "\t\t\t\t[2]  Add New Client.\n";
            cout << "\t\t\t\t[3]  Delete Client.\n";
            cout << "\t\t\t\t[4]  Update Client Info.\n";
            cout << "\t\t\t\t[5]  Find Client.\n";
            cout << "\t\t\t\t[6]  Transactions.\n";
            cout << "\t\t\t\t[7]  Manage Users.\n";
            cout << "\t\t\t\t[8]  Login Register.\n";
            cout << "\t\t\t\t[9]  Currency Exchange.\n";
            cout << "\t\t\t\t[10] Logout.\n";
            cout << "\t\t\t==========================================================\n";
        }

        static short _ReadMainMenueChoice() {
            short YourChoice;
            cout << "\t\t\tChoose What do you want to do? [From 1 To 10]: ";
            cin >> YourChoice;
            while (YourChoice < 1 || YourChoice > 10) {
                cout << "\t\t\tWrong Choice, Please Choose What do you want to do? [From 1 To 10]: ";
                cin >> YourChoice;
            }
            return YourChoice;
        }

        static void _PerformMainMenueChoice(short YourChoice) {
            switch (YourChoice) {
                case 1: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pListClients) {
                        clsClientListScreen::ShowClientListScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 2: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pAddNewClient) {
                        clsAddNewClientScreen::AddNewClientScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 3: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pDeleteClient) {
                        clsDeleteClientScreen::DeleteClientScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 4: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pUpdateClients) {
                        clsUpdateClientInfoScreen::UpdateClientInfoScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 5: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pFindClient) {
                        clsFindClientScreen::FindClientScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 6: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pTranactions) {
                        clsTransactionsScreen::TransactionsScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 7: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pManageUsers) {
                        clsManageUsersScreen::ManageUsersScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 8: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pLoginRegister) {
                        clsLoginRegisterScreen::LoginRegister();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 9: {
                    if(CurrentUser.GetPermissions() & clsUser::enPermissions::pCurrencyExchange) {
                        clsCurrencyExchangeScreen::CurrencyExchangeScreen();
                    } else {
                        clsAccessDeniedScreen::AccessDenied();
                    }
                    _PrintMainMenueContent();
                    break;
                }
                case 10: {
                    clsLogoutScreen::LogoutScreen();
                    break;
                }
            }
        }

        static void _PrintMainMenueContent() {
            _ShowMainMenueOptions();
            _PerformMainMenueChoice(_ReadMainMenueChoice());
        }

    public:

        static void ShowMainMenue() {
            _PrintMainMenueContent();
        }
};