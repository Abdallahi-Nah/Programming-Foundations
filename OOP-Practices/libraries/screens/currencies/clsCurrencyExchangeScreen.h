#pragma once
#include "../user/clsUpdateUserScreen.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../clsHeader.h"
#include "./clsListCurrenciesExchangeScreen.h"
#include "./clsCurrencyCalculatorScreen.h"
#include "../user/clsDeleteUserScreen.h"
#include "./clsUpdateCurrencyScreen.h"
#include "./clsFindCurrencyScreen.h"

class clsCurrencyExchangeScreen : public clsScreen {
    private:
        static void _ShowCurrencyExchangeMenueOptions() {
            system("clear");
            clsHeader::PrintHeader("Currency Exchange Screen", 
            "Currency Exchange Menue");
            cout << "\t\t\t\t[1] List Currencies.\n";
            cout << "\t\t\t\t[2] Find Currency.\n";
            cout << "\t\t\t\t[3] Update Rate.\n";
            cout << "\t\t\t\t[4] Currency Calculator.\n";
            cout << "\t\t\t\t[5] Main Menue.\n";
            cout << "\t\t\t==========================================================\n";
        }

        static short _ReadCurrencyExchangeMenueChoice() {
            short YourChoice;
            cout << "\t\t\tChoose What do you want to do? [From 1 To 5]: ";
            cin >> YourChoice;
            while (YourChoice < 1 || YourChoice > 5) {
                cout << "\t\t\tWrong Choice, Please Choose What do you want to do? [From 1 To 5]: ";
                cin >> YourChoice;
            }
            return YourChoice;
        }

        static void _PerformCurrencyExchangeMenueChoice(short YourChoice) {
            switch (YourChoice) {
                case 1: {
                    clsListCurrenciesExchangeScreen::ListCurrenciesScreen();
                    break;
                }
                case 2: {
                    clsFindCurrencyScreen::FindCurrencyScreen();
                    break;
                }
                case 3: {
                    clsUpdateCurrencyScreen::UpdateCurrencyScreen();
                    break;
                }
                case 4: {
                    clsCurrencyCalculatorScreen::CurrencyCalculatorScreen();
                    break;
                }            
                case 5: {
                    break;
                }
            }
        }

        static void _PrintCurrencyExchangeMenueContent() {
            _ShowCurrencyExchangeMenueOptions();
            _PerformCurrencyExchangeMenueChoice(_ReadCurrencyExchangeMenueChoice());
        }

        static void _CurrencyExchangeMenue() {
            short Choice;
            do {
                _ShowCurrencyExchangeMenueOptions();
                Choice = _ReadCurrencyExchangeMenueChoice();
                _PerformCurrencyExchangeMenueChoice(Choice);
            } while (Choice != 5);
        }

    public:
        static void CurrencyExchangeScreen() {
            system("clear");
            _CurrencyExchangeMenue();
        }
};