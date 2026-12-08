#pragma once
#include "clsCurrencyPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../core/clsCurrency.h"
#include "../clsHeader.h"
#include "../../lib/clsInputValidate.h"
#include "../../lib/clsUtil.h"
#include <string>

class clsFindCurrencyScreen : protected clsScreen {
    private:
        static void _ShowCurrencySearchMenueOptions() {
            cout << "\n\t\t\t\tYou want to Find Currency By : \n";
            cout << "\t\t\t\t[1] Currency Code.\n";
            cout << "\t\t\t\t[2] Country Name.\n";
            cout << "\t\t\t==========================================================\n";
        }

        static short _ReadCurrencySearchMenueChoice() {
            short YourChoice;
            cout << "\t\t\tChoose What do you want to do? [From 1 To 2]: ";
            cin >> YourChoice;
            while (YourChoice < 1 || YourChoice > 2) {
                cout << "\t\t\tWrong Choice, Please Choose What do you want to do? [From 1 To 2]: ";
                cin >> YourChoice;
            }
            return YourChoice;
        }

        static void _FindCurrency() {
            _ShowCurrencySearchMenueOptions();
            short answer = _ReadCurrencySearchMenueChoice();
            clsCurrency Currency = clsCurrency::FindByCode("");
            
            switch (answer) {
                case 1:
                    {
                        string CurrencyCode = clsInputValidate::readString(
                        "\nPlease enter Currency Code : ");
                        Currency = clsCurrency::FindByCode(CurrencyCode);
                        break;
                    }
                case 2: 
                    {
                       string CountryName = clsInputValidate::readString(
                       "\nPlease enter Country Name : ");
                       Currency = clsCurrency::FindByCountry(CountryName);
                        break; 
                    }
            }

            if(!Currency.IsEmpty()) {
                clsCurrencyPrinter::PrintCurrency(Currency);
            } else {
                cout << "\nThe Currency With Code Is Not Found\n";
            }
        }

    public: 
        static void FindCurrencyScreen() {
            system("clear");
            clsHeader::PrintHeader("Currency Exchange Screen", "Find Currency Screen");
            _FindCurrency();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Currency Exchange Menue Screen...");
        }
};