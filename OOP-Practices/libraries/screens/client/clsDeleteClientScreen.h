#pragma once
#include "./clsClientPrinter.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../lib/clsInputValidate.h"
#include "../../core/clsBankClient.h"
#include "../clsHeader.h"
#include "../../lib/clsUtil.h"

class clsDeleteClientScreen : public clsScreen {
    private:
        static void _DeleteClient() {
            cout << "Please Enter Client Account Number: ";
            string ClientAccountNumber = clsInputValidate::readString();

            while (!clsBankClient::isClientExist(ClientAccountNumber)) {
                cout << "Account Number is Not Found, Choose another one: ";
                ClientAccountNumber = clsInputValidate::readString();
            }

            clsBankClient Client = clsBankClient::Find(ClientAccountNumber);

            clsClientPrinter::PrintClient(Client);
            string answer = "";

            cout << "\n\nAre You Sure you want to delete this client y/n? ";
            cin >> answer;

            if(answer == "y" || answer == "Y") {
                Client.DeleteClient();
                cout << "\n\nClient Deleted Successfully :-)\n";
                clsClientPrinter::PrintClient(Client);
            }
        }

    public:
        static void DeleteClientScreen() {
            system("clear");
            clsHeader::PrintHeader("Client Screen", "Delete Client Screen");          
            _DeleteClient();
            _WaitForEnter();
        }
};