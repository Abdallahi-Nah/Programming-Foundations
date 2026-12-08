#pragma once
#include "../../core/clsBankClient.h"
#include <vector>
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include <iomanip>
#include "../clsHeader.h"

class clsTransferRegisterLogScreen : public clsScreen {
    private:
        static void _PrintHeaderOfTheTable(vector<clsBankClient::_stTransferRegisterLog> vStTransferRegisterLogs) {
            cout << "\n\t\t\t\t\t(" << vStTransferRegisterLogs.size() << ") Reccord(s).";
            cout << "\n____________________________________________________________";
            cout << "_________________________________________\n" << endl;

            cout << "| " << left << setw(22) << "Date / Time";
            cout << "| " << left << setw(12) << "S.Account";
            cout << "| " << left << setw(12) << "D.Account";
            cout << "| " << left << setw(12) << "Amount";
            cout << "| " << left << setw(12) << "S.Balance";
            cout << "| " << left << setw(12) << "D.Balance";
            cout << "| " << left << setw(12) << "User";
            cout << "\n____________________________________________________________";
            cout << "_________________________________________\n" << endl;
        }

        static void _PrintTransferRegistersRecordLine(clsBankClient::_stTransferRegisterLog stTransferRegisterLog) {
            cout << "| " << setw(22) << left << stTransferRegisterLog._DateTime;
            cout << "| " << setw(12) << left << stTransferRegisterLog._SourceAccount;
            cout << "| " << setw(12) << left << stTransferRegisterLog._DestinationAccount;
            cout << "| " << setw(12) << left << stTransferRegisterLog._Amount;
            cout << "| " << setw(12) << left << stTransferRegisterLog._SourceBalance;
            cout << "| " << setw(12) << left << stTransferRegisterLog._DestinationBalance;
            cout << "| " << setw(12) << left << stTransferRegisterLog.UserName;
        }

        static void _ShowTransferRegisters() {
            vector <clsBankClient::_stTransferRegisterLog> vStTransferRegisterLogs = clsBankClient::GetTransferRegisterLogList();
            _PrintHeaderOfTheTable(vStTransferRegisterLogs);

            if(vStTransferRegisterLogs.size() == 0) {
                cout << "\t\t\t\tNo Login Registers Available In the System!";
            } else {
                for (clsBankClient::_stTransferRegisterLog stTransferRegisterLog : vStTransferRegisterLogs) {
                    _PrintTransferRegistersRecordLine(stTransferRegisterLog);
                    cout << endl;
                }
                cout << "\n____________________________________________________________";
                cout << "_________________________________________\n" << endl;
            }
        }

    public:
        static void TransferRegisterLog() {
            system("clear");
            clsHeader::PrintHeader("Transactions Screen", "Transfer Register Screen");
            _ShowTransferRegisters();
            _WaitForEnter("\n\t\t\t\tPress Enter To Go Back To Transactions Menue Screen...");
        }
};