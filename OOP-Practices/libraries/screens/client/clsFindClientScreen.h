#pragma once
#include "./clsClientPrinter.h"
#include <cstddef>
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../core/clsBankClient.h"
#include "../clsHeader.h"
#include "../../lib/clsInputValidate.h"
#include "../../lib/clsUtil.h"
#include <string>

class clsFindClientScreen : public clsScreen {
    private:


        static void _FindClient() {
            string ClientAccountNumber = clsInputValidate::readString(
                "Please enter the client account number: ");
            clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
            if(!Client.isEmpty()) {
                clsClientPrinter::PrintClient(Client);
            } else {
                cout << "\nThe Client With Account Number (" << ClientAccountNumber << ") Is Not Found";
            }
        }

    public:
        static void FindClientScreen() {
            system("clear");
            clsHeader::PrintHeader("Client Screen", "Find Client Screen");\
            _FindClient();
            _WaitForEnter();
        }
};