#pragma once
#include "../client/clsClientPrinter.h"
#include <string>
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../clsHeader.h"
#include "../../core/clsBankClient.h"
#include "../../lib/clsInputValidate.h"
#include "../../lib/clsUtil.h"
#include "../clsHeader.h"

class clsWithdrawScreen : public clsScreen {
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

        static double _ReadWithdrawAmmount(clsBankClient Client) {
            double WithdrawAmount = 0;
            do {
                WithdrawAmount = clsInputValidate::readDoubleNumber(
                "\n\nPlease enter a withdraw amount greater than 0 And Less than Or Equal " 
                + clsUtil::FormatNumber(Client.GetAccountBalance()) + ": ");
            }while(WithdrawAmount <= 0 || WithdrawAmount >= Client.GetAccountBalance());

            return WithdrawAmount;
        }

        static void _WithdrawAmmount() {
            clsHeader::PrintHeader("Transactions Screen", 
            "Withdraw Screen");
            clsBankClient Client = _ReadClientAccountNumber();
            double WithdrawAmmount = _ReadWithdrawAmmount(Client);
            cout << "\n\t\t\t\t\033[34mAre you sure you want to withdraw this ammount (y/n) : \033[0m";
            char answer;
            cin >> answer;
            if (answer == 'y' || answer == 'Y') {
                if(Client.WithdrawAmmount(WithdrawAmmount)) {
                    cout << "\n\t\t\t\t\033[32mThe Amount Withdrawed Successfully :-)\033[0m";
                    clsClientPrinter::PrintClient(Client);
                } else {
                    if(Client.GetAccountBalance() < WithdrawAmmount) {
                        cout << "\n\t\t\t\t\033[31mThe Amount was not Withdrawed Successfully\nBecause Your Account Balance Less Than The Withdraw Amount :-(\033[0m"; 
                        clsClientPrinter::PrintClient(Client);
                    } else {
                       cout << "\n\t\t\t\t\033[31mThe Amount was not Withdrawed Successfully :-(\033[0m"; 
                        clsClientPrinter::PrintClient(Client); 
                    }
                }
            } else {
                cout << "\n\t\t\t\t\033[34mThe Amount was not Withdrawed\033[0m"; 
                clsClientPrinter::PrintClient(Client); 
            }
        }

    public:
        static void WithdrawScreen() {
            system("clear");
            _WithdrawAmmount();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Transactions Menue Screen...");
        }
};