#pragma once
using namespace std;
#include <iostream>
#include "../../core/clsBankClient.h"

class clsReadClientInfo {
    public:
        static void ReadClientInfo(clsBankClient& Client) {
            cout << "\nEnter FirstName: ";
            Client.SetFirstName(clsInputValidate::readString());
            cout << "\nEnter LastName: ";
            Client.SetLastName(clsInputValidate::readString());
            cout << "\nEnter Email: ";
            Client.SetEmail(clsInputValidate::readString());
            cout << "\nEnter Phone: ";
            Client.SetPhone(clsInputValidate::readString());
            cout << "\nEnter PinCode: ";
            Client.SetPinCode(clsInputValidate::readString());
            cout << "\nEnter Account Balance: ";
            Client.SetAccountBalance(clsInputValidate::readDouble());
        } 
};