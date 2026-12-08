#pragma once
#include "../../lib/clsInputValidate.h"
using namespace std;
#include <iostream>
#include "../clsHeader.h"
#include "../clsScreen.h"
#include "../../core/clsBankClient.h"

class clsTransferScreen : protected clsScreen {
    private:
        static void _PrintClient(clsBankClient Client) {
            cout << "\nClient Card:";
            cout << "\n----------------------------------------";
            cout << "\nFull Name      :    " << Client.GetFullName();
            cout << "\nAcc. Number    :    " << Client.GetAccountNumber();
            cout << "\nBalance        :    " << Client.GetAccountBalance();
            cout << "\n----------------------------------------";
        }

        static clsBankClient _FindClient(string message) {
            string ClientAccountNumber = clsInputValidate::readString(message);
            clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
            while (Client.isEmpty()) {
                cout << "\nThe Client With Account Number (" << ClientAccountNumber << ") Is Not Found";
                ClientAccountNumber = clsInputValidate::readString(message);
                Client = clsBankClient::Find(ClientAccountNumber);
            }

            _PrintClient(Client);
            return Client;
        }

        static void _Transfer() {
            clsBankClient ClientFrom = _FindClient(
                "\n\nPlease Enter Account Number To Transfer From: ");
            clsBankClient ClientTo = _FindClient(
                "\n\nPlease Enter Account Number To Transfer To: ");
            
            if(ClientFrom.GetAccountNumber() == ClientTo.GetAccountNumber()) {
                cout << "\n\nCannot transfer to the same account";
                return;
            }

            if(ClientFrom.GetAccountBalance() <= 0) {
                cout << "\n\nThe Client Balance is less or equal than 0";
                return;
            }

            cout << "\n\nEnter Transfer Amount : ";
            double TransferAmount = clsInputValidate::readDouble();

            while(TransferAmount > ClientFrom.GetAccountBalance() || TransferAmount <= 0) {
                cout << "\n\nInvalid Amount, Enter Another Amount : ";
                TransferAmount = clsInputValidate::readDouble(); 
            }

            cout << "\n\t\t\t\t\033[34mAre you sure you want to perform this operation (y/n) : \033[0m";
            char answer;
            cin >> answer;

            if(answer == 'y' || answer == 'Y') {
                bool response = ClientFrom.Transfer(TransferAmount, ClientTo);
                if(response) {
                    cout << "\n\t\t\t\t\033[32mThe Transfer Done Successfully\033[0m";
                    _PrintClient(ClientFrom);
                    _PrintClient(ClientTo);
                } else {
                    cout << "\n\t\t\t\t\033[31mThe Transfer Failed\033[0m";
                }
            } else {
                cout << "\n\t\t\t\t\033[31mOperation cancelled\033[0m";
            }

        }

    public:
        static void TransferScreen() {
            system("clear");
            clsHeader::PrintHeader("Transactions Screen", 
            "Transfer Screen");
            _Transfer();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Transactions Menue Screen...");
        }
};