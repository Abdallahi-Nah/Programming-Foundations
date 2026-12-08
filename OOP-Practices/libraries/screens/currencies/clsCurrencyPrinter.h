#pragma once
#include <iostream>
#include "../../core/clsCurrency.h"
using namespace std;

class clsCurrencyPrinter {
public:
    static void PrintCurrency(clsCurrency Currency) {
        cout << "\nCurrency Card:";
        cout << "\n----------------------------------------";
        cout << "\nCountry Name              :    " << Currency.GetCountryName();
        cout << "\nCurrency Code             :    " << Currency.GetCurrencyCode();
        cout << "\nCurrency Name             :    " << Currency.GetCurrencyName();
        cout << "\nCurrency Rate  / 1$       :    " << Currency.GetCurrencyRate();
        cout << "\n----------------------------------------";
    }
};
