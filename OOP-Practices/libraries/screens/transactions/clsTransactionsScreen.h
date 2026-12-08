#pragma once
#include "../../lib/clsInputValidate.h"
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../clsHeader.h"
#include "./clsDepositScreen.h"
#include "./clsWithdrawScreen.h"
#include "./clsTotalBalancesScreen.h"
#include "./clsTransferScreen.h"
#include "./clsTransferRegisterLogScreen.h"

class clsTransactionsScreen : public clsScreen {
    private:

        static void _ShowTransactionsMenueOptions() {
            system("clear");
            clsHeader::PrintHeader("Transactions Screen", 
            "Transactions Menue");
            cout << "\t\t\t\t[1] Deposit.\n";
            cout << "\t\t\t\t[2] Withdraw.\n";
            cout << "\t\t\t\t[3] Total Balances.\n";
            cout << "\t\t\t\t[4] Transfer.\n";
            cout << "\t\t\t\t[5] Transfer Log.\n";
            cout << "\t\t\t\t[6] Main Menue.\n";
            cout << "\t\t\t==========================================================\n";
        }

        static short _ReadTransactionsMenueChoice() {
            cout << "\t\t\tChoose What do you want to do? [From 1 To 6]: ";
            short YourChoice = clsInputValidate::readIntNumber();
            while (YourChoice < 1 || YourChoice > 6) {
                cout << "\t\t\tWrong Choice, Please Choose What do you want to do? [From 1 To 6]: ";
                YourChoice = clsInputValidate::readIntNumber();
            }
            return YourChoice;
        }

        static void _PerformTransactionsMenueChoice(short YourChoice) {
            switch (YourChoice) {
                case 1: {
                    clsDepositScreen::DepositScreen();
                    break;
                }
                case 2: {
                    clsWithdrawScreen::WithdrawScreen();
                    break;
                }
                case 3: {
                    clsTotalBalancesScreen::TotalBalancesScreen();
                    break;
                }
                case 4: {
                    clsTransferScreen::TransferScreen();
                    break;
                }
                case 5: {
                    clsTransferRegisterLogScreen::TransferRegisterLog();
                    break;
                }
                case 6: {
                    break;
                }
            }
        }

        static void _TransactionsMenue() {
            short Choice;
            do {
                _ShowTransactionsMenueOptions();
                Choice = _ReadTransactionsMenueChoice();
                _PerformTransactionsMenueChoice(Choice);
            } while (Choice != 6);
        }

    public:
        static void TransactionsScreen() {
            system("clear");
            _TransactionsMenue();
        }
};