#pragma once
#include <vector>
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../core/clsBankClient.h"
#include <iomanip>
#include "../clsHeader.h"

class clsTotalBalancesScreen : public clsScreen {
    private:
        static void _PrintHeaderOfTheTable(vector<clsBankClient> vClients) {
            cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

            cout << "| " << left << setw(15) << "Account Number";
            cout << "| " << left << setw(20) << "Client Name";
            cout << "| " << left << setw(12) << "Balance";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;
        }

        static void _PrintClientRecordLineV2(clsBankClient Client) {
            cout << "| " << setw(15) << left << Client.GetAccountNumber();
            cout << "| " << setw(20) << left << Client.GetFullName();
            cout << "| " << setw(12) << left << Client.GetAccountBalance();
        }

        static void _ShowTotalBalances() {
            vector <clsBankClient> vClients = clsBankClient::GetClientsList();
            _PrintHeaderOfTheTable(vClients);

            double TotalBalances = clsBankClient::GetTotalBalances();

            if(vClients.size() == 0) {
                cout << "\t\t\t\tNo Clients Available In the System!"; 
                cout << "\n\t\t\t\t\tTotal Balances = " << TotalBalances;
                cout << "\n\t\t\t\t\t( " << clsString::NumberToText(TotalBalances) << " )";
            } else {
                for (clsBankClient Client : vClients) {
                    _PrintClientRecordLineV2(Client);
                    cout << endl;
                }
                cout << "\n_______________________________________________________";
                cout << "_________________________________________\n" << endl;
                cout << "\n\t\t\t\t\tTotal Balances = " << TotalBalances;
                cout << "\n\t\t\t\t\t( " << clsString::NumberToText(TotalBalances) << " )";
            }
        }

    public:
        static void TotalBalancesScreen() {
            system("clear");
            clsHeader::PrintHeader("Transactions Screen", "Total Balances Screen");
            _ShowTotalBalances();
            _WaitForEnter("\n\n\t\t\t\tPress Enter To Go Back To Transactions Menue Screen...");
        }
};