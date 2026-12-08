#pragma once
#include "./clsClientPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../core/clsBankClient.h"
#include "../../lib/clsInputValidate.h"
#include "../clsHeader.h"
#include "./clsReadClientInfo.h"
#include "../../lib/clsUtil.h"

class clsAddNewClientScreen : public clsScreen {
    private:

        static void _AddNewClient() {
            cout << "Please Enter Client Account Number: ";
            string ClientAccountNumber = clsInputValidate::readString();

            while (clsBankClient::isClientExist(ClientAccountNumber)) {
                cout << "Account Number Exist, Choose another one: ";
                ClientAccountNumber = clsInputValidate::readString();
            }

            clsBankClient NewClient = clsBankClient::GetAddNewClientObject(ClientAccountNumber);

            clsReadClientInfo::ReadClientInfo(NewClient);

            clsBankClient::enSaveResults enResults;

            enResults = NewClient.Save();

            switch (enResults) {
                case clsBankClient::enSaveResults::enSucceeded: {
                    cout << "\nClient Added Successfully :-)\n";
                    clsClientPrinter::PrintClient(NewClient);
                    break;
                }
                case clsBankClient::enSaveResults::enFailedEmptyObject: {
                    cout << "\nError Account Was Not Saved, Because It's Empty\n";
                    break;
                }

                case clsBankClient::enSaveResults::enFailedAccountNumberExist: {
                    cout << "\nClient Not Added, Because The Account Number Already Exist\n";
                    break;
                }
            }
        }

    public:
        static void AddNewClientScreen() {
            system("clear");
            clsHeader::PrintHeader("Client Screen", "Add New Client Screen");
            _AddNewClient();
            _WaitForEnter();
        }
};