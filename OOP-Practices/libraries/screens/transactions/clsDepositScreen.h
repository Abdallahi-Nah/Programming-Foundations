#pragma once
#include "../client/clsClientPrinter.h"
#include <cstddef>
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../clsHeader.h"
#include "../../core/clsBankClient.h"
#include "../../lib/clsInputValidate.h"
#include "../../lib/clsUtil.h"
#include "../clsHeader.h"

class clsDepositScreen : public clsScreen {
    private:
        static clsBankClient _ReadClientAccountNumber() {
            string ClientAccountNumber = clsInputValidate::readString(
                "Please enter the client account number: ");
            clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
            while(Client.isEmpty()) {
                cout << "The Client With Account Number (" << ClientAccountNumber << ") Is Not Found";
                ClientAccountNumber = clsInputValidate::readString(
                "\nPlease enter another client account number: ");
                Client = clsBankClient::Find(ClientAccountNumber);
            }

            clsClientPrinter::PrintClient(Client);
            return Client;
        }

        static double _ReadDepositAmmount() {
            double DepositAmount = 0;
            do {
                DepositAmount = clsInputValidate::readDoubleNumber(
                "\n\nPlease enter a deposit amount greater than 0 : ");
            }while(DepositAmount <= 0);

            return DepositAmount;
        }

        static void _DepositAmmount() {
            clsHeader::PrintHeader("Transactions Screen", 
            "Deposit Screen");
            clsBankClient Client = _ReadClientAccountNumber();
            double DepositAmmount = _ReadDepositAmmount();
            cout << "\n\t\t\t\t\033[34mAre you sure you want to add this ammount (y/n) : \033[0m";
            char answer;
            cin >> answer;
            if (answer == 'y' || answer == 'Y') {
                if(Client.DepositAmmount(DepositAmmount)) {
                    cout << "\n\t\t\t\t\033[32mThe Amount Deposit Successfully :-)\033[0m";
                    clsClientPrinter::PrintClient(Client);
                } else {
                cout << "\n\t\t\t\t\033[31mThe Amount was not Deposit Successfully :-(\033[0m"; 
                clsClientPrinter::PrintClient(Client);
                }
            } else {
                cout << "\n\t\t\t\t\033[34mThe Amount was not Deposit\033[0m"; 
                clsClientPrinter::PrintClient(Client); 
            }
        }

    public:
        static void DepositScreen() {
            system("clear");
            _DepositAmmount();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Transactions Menue Screen...");
        }
};