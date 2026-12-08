#pragma once
#include <iostream>
using namespace std;
#include "../clsScreen.h"
#include "../clsHeader.h"
#include "../../lib/clsInputValidate.h"
#include "../../core/clsCurrency.h"
#include "clsCurrencyPrinter.h"

class clsUpdateCurrencyScreen : protected clsScreen {
    private:
        static void _UpdateCurrencyRate() {
            cout << "Please Enter Currency Code : ";
            string CurrencyCode = clsInputValidate::readString();

            while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {
                cout << "Currency Code is Not Found, Choose another one: ";
                CurrencyCode = clsInputValidate::readString();
            }

            clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
            clsCurrencyPrinter::PrintCurrency(Currency);

            cout << "\n\nAre you sure you want to update the rate of this Currency (y/n) :";
            char answer;
            cin >> answer;

            if(answer == 'y' || answer == 'Y') {
                cout << "\n\nUpdate Currency Rate :\n\n";
                cout << "----------------------------------------\n";
                cout << "Enter the new rate : ";
                double newRate = clsInputValidate::readDouble();
                Currency.UpdateCurrencyRate(newRate);
                cout << "\nCurrency Updated Successfully :-)\n";
                clsCurrencyPrinter::PrintCurrency(Currency);
            }    
        }

    public:
        static void UpdateCurrencyScreen() {
            system("clear");
            clsHeader::PrintHeader("Currency Exchange Screen", "Update Currency Screen");
            _UpdateCurrencyRate();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Currency Exchange Menue Screen...");
        }
}; 