#pragma once
#include "../clsScreen.h"
#include "../clsScreen.h"
#include "../../core/clsBankClient.h"
#include <vector>
using namespace std;
#include <iostream>
#include <iomanip>
#include "../clsHeader.h"

class clsClientListScreen : public clsScreen {
    private:
        static void _PrintHeader(vector<clsBankClient> vClients) {
            cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

            cout << "| " << left << setw(15) << "Accout Number";
            cout << "| " << left << setw(20) << "Client Name";
            cout << "| " << left << setw(12) << "Phone";
            cout << "| " << left << setw(20) << "Email";
            cout << "| " << left << setw(10) << "Pin Code";
            cout << "| " << left << setw(12) << "Balance";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;
        }

        static void _PrintClientRecordLine(clsBankClient Client) {
            cout << "| " << setw(15) << left << Client.GetAccountNumber();
            cout << "| " << setw(20) << left << Client.GetFullName();
            cout << "| " << setw(12) << left << Client.GetPhone();
            cout << "| " << setw(20) << left << Client.GetEmail();
            cout << "| " << setw(10) << left << Client.GetPinCode();
            cout << "| " << setw(12) << left << Client.GetAccountBalance();
        }

        static void _ShowClientsList() {
            vector<clsBankClient> vClients = clsBankClient::GetClientsList();
            _PrintHeader(vClients);

            if(vClients.size() == 0) {
                cout << "\t\t\t\tNo Clients Available In the System!";
            } else {
                for (clsBankClient Client : vClients) {
                    _PrintClientRecordLine(Client);
                    cout << endl;
                }

                cout << "\n_______________________________________________________";
                cout << "_________________________________________\n" << endl;
            }
        }
        
    public:
        static void ShowClientListScreen() {
            system("clear");
            clsHeader::PrintHeader("Client Screen", "List Clients");
            _ShowClientsList();          
            _WaitForEnter();
        }
};