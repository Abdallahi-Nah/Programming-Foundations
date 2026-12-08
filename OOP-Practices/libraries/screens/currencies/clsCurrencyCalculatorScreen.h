#pragma once
#include <cstdlib>
#include <iostream>
using namespace std;
#include "../clsScreen.h"
#include "../clsHeader.h"
#include <string>
#include "../../lib/clsInputValidate.h"
#include "../../core/clsCurrency.h"
#include "clsCurrencyPrinter.h"
#include "../../lib/clsString.h"

class clsCurrencyCalculatorScreen : protected clsScreen {
    private:
        static string _ReadCurrencyCode(string message) {
            cout << message;
            string currencyCode = clsInputValidate::readString();
            return currencyCode;
        }

        static double _ReadAmountExchange(string message) {
            cout << message;
            double amountExchange = clsInputValidate::readDouble();
            return amountExchange;
        }

        static void _CurrencyCalculator() {
            char answer = 'n';
            do {
                string SourceCurrencyCode = _ReadCurrencyCode("\nEnter source currency code (e.g., USD, EUR) : ");

                while (!clsCurrency::IsCurrencyExist(SourceCurrencyCode)) {
                    cout << "Source Currency Code is Not Found, Choose another one: ";
                    SourceCurrencyCode = clsInputValidate::readString();
                }

                string DestinationCurrencyCode = _ReadCurrencyCode("\nEnter destination currency code (e.g., USD, EUR) : ");

                while (!clsCurrency::IsCurrencyExist(DestinationCurrencyCode)) {
                    cout << "Destination Currency Code is Not Found, Choose another one: ";
                    DestinationCurrencyCode = clsInputValidate::readString();
                }

                double amountExchange = _ReadAmountExchange("\nEnter amount to Exchange : ");
                clsCurrency SourceCurrency = clsCurrency::FindByCode(SourceCurrencyCode);
                
                cout << "\n\nConvert From :\n\n";
                cout << "----------------------------------------\n";
                clsCurrencyPrinter::PrintCurrency(SourceCurrency);
                double AmountInUSD = SourceCurrency.ConvertToUSD(amountExchange);
                cout <<  "\n" << amountExchange << " " << clsString::UpperAllString(SourceCurrencyCode)
                        << " = " << AmountInUSD << " USD" << endl;

                if(clsString::UpperAllString(DestinationCurrencyCode) != "USD") {
                    clsCurrency DestinationCurrency = clsCurrency::FindByCode(DestinationCurrencyCode);
                
                    cout << "\n\nConverting from USD To :\n\n";
                    cout << "----------------------------------------\n";
                    clsCurrencyPrinter::PrintCurrency(DestinationCurrency);
                    double FinalAmount = DestinationCurrency.ConvertFromUSD(AmountInUSD);
                    cout <<  "\n" << AmountInUSD << " USD = " << FinalAmount << " "
                         << clsString::UpperAllString(DestinationCurrencyCode) << endl;
                }

                cout << "\n\nDo you want to perform another calculation? y/n? : ";
                cin >> answer;
            } while(answer == 'y' || answer == 'Y');
        }

    public:
        static void CurrencyCalculatorScreen() {
            system("clear");
            clsHeader::PrintHeader("Currency Exchange Screen", "Currency Calculator Screen");
            _CurrencyCalculator();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Currency Exchange Menue Screen...");
        }
};