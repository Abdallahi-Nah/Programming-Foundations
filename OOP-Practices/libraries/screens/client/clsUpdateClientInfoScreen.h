#pragma once
#include "./clsClientPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../lib/clsInputValidate.h"
#include "../../core/clsBankClient.h"
#include "./clsReadClientInfo.h"
#include "../clsHeader.h"
#include "../../lib/clsUtil.h"

class clsUpdateClientInfoScreen : public clsScreen {
    private:
        static void _UpdateClient() {
            cout << "Please Enter Client Account Number: ";
            string ClientAccountNumber = clsInputValidate::readString();

            while (!clsBankClient::isClientExist(ClientAccountNumber)) {
                cout << "Account Number is Not Found, Choose another one: ";
                ClientAccountNumber = clsInputValidate::readString();
            }

            clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
            clsClientPrinter::PrintClient(Client);

            cout << "\n\nUpdate Client Info:\n\n";
            cout << "----------------------------------------\n";
            clsReadClientInfo::ReadClientInfo(Client);

            clsBankClient::enSaveResults enSaveResults;

            enSaveResults = Client.Save();

            switch (enSaveResults) {
                case clsBankClient::enSaveResults::enSucceeded: {
                    cout << "\nAccount Updated Successfully :-)\n";
                    clsClientPrinter::PrintClient(Client);
                    break;
                }
                case clsBankClient::enSaveResults::enFailedEmptyObject: {
                    cout << "\nError Account Was Not Saved, Because It's Empty\n";
                    break;
                }

            }    
        }

    public:
        static void UpdateClientInfoScreen() {
            system("clear");
            clsHeader::PrintHeader("Client Screen", "Update Client Screen");
            _UpdateClient();
            _WaitForEnter();
        }
};