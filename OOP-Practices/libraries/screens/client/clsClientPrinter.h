#pragma once
#include <iostream>
#include "../../core/clsBankClient.h"
using namespace std;

class clsClientPrinter {
public:
    static void PrintClient(clsBankClient Client) {
        cout << "\nClient Card:";
        cout << "\n----------------------------------------";
        cout << "\nFirstName      :    " << Client.GetFirstName();
        cout << "\nLastName       :    " << Client.GetLastName();
        cout << "\nFullName       :    " << Client.GetFullName();
        cout << "\nEmail          :    " << Client.GetEmail();
        cout << "\nPhone          :    " << Client.GetPhone();
        cout << "\nAcc. Number    :    " << Client.GetAccountNumber();
        cout << "\nPassword       :    " << Client.GetPinCode();
        cout << "\nBalance        :    " << Client.GetAccountBalance();
        cout << "\n----------------------------------------";
    }
};
