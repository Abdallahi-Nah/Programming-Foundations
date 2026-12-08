#pragma once
using namespace std;
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../core/clsCurrency.h"
#include "../clsHeader.h"

class clsListCurrenciesExchangeScreen : protected clsScreen {
    private:
        static void _PrintHeader(vector<clsCurrency> vCurrencies) {
            cout << "\n\t\t\t\t\tCurrencies List (" << vCurrencies.size() << ") Currencie(s).";
            cout << "\n_______________________________________________________";
            cout << "__________________________________________________________\n" << endl;

            cout << "| " << left << setw(28) << "Country Name";
            cout << "| " << left << setw(15) << "Currency Code";
            cout << "| " << left << setw(40) << "Currency Name";
            cout << "| " << left << setw(20) << "Currency Rate / 1$";
            
            cout << "\n_______________________________________________________";
            cout << "__________________________________________________________\n" << endl;
        }

        static void _PrintCurrencyRecordLine(clsCurrency Currency) {
            cout << "| " << setw(28) << left << Currency.GetCountryName();
            cout << "| " << setw(15) << left << Currency.GetCurrencyCode();
            cout << "| " << setw(40) << left << Currency.GetCurrencyName();
            cout << "| " << setw(20) << left << Currency.GetCurrencyRate();
        }

        static void _ShowCurrenciesList() {
            vector<clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();
            _PrintHeader(vCurrencies);

            if(vCurrencies.size() == 0) {
                cout << "\t\t\t\tNo Currencies Available In the System!";
            } else {
                for (clsCurrency Currency : vCurrencies) {
                    _PrintCurrencyRecordLine(Currency);
                    cout << endl;
                }

                cout << "\n_______________________________________________________";
                cout << "__________________________________________________________\n" << endl;
            }
        }

    public: 
        static void ListCurrenciesScreen() {
            system("clear");
            clsHeader::PrintHeader("Currencies Exchange Screen", "List Currencies Screen");
            _ShowCurrenciesList();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Currencies Exchange Menue Screen...");
        }
};