#pragma once
#include "./Global.h"
#include <cstdio>
#include <iostream>
#include "../lib/clsString.h"
#include "./clsPerson.h"
#include "../lib/clsInputValidate.h"
#include <string>
#include <vector>
#include <fstream>
#include "./Global.h"

using namespace std;

class clsBankClient : public clsPerson {
public:
    struct _stTransferRegisterLog {
        string _DateTime;
        string _SourceAccount;
        string _DestinationAccount;
        double _Amount;
        double _SourceBalance;
        double _DestinationBalance;
        string UserName;
    };
private:
    enum enMode  {EmptyMode = 0, UpdateMode = 1, 
    AddNewMode = 2, DeleteMode = 3};
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    double _AccountBalance;

    static clsBankClient _ConvertLineToObject(string Line) {
        vector<string> vData = clsString::Split(Line, "#//#");

        return clsBankClient(vData[0], vData[1], vData[2], vData[3],
         enMode::UpdateMode, vData[4], vData[5], stod(vData[6]));
    }

    static string _ConvertClientObjectToLine(clsBankClient Client, 
    string Seperator = "#//#") {
        string Line = "";

        Line += Client.GetFirstName() + Seperator;
        Line += Client.GetLastName() + Seperator;
        Line += Client.GetEmail() + Seperator;
        Line += Client.GetPhone() + Seperator;
        Line += Client.GetAccountNumber() + Seperator;
        Line += Client.GetPinCode() + Seperator;
        Line += to_string(Client.GetAccountBalance());

        return Line;
    }

    static vector<clsBankClient> _LoadClientsDataFromFile() {
        vector<clsBankClient> vClients;
        fstream MyFile;
        MyFile.open("data/Clients.txt", ios::in);

        if(MyFile.is_open()) {
            string Line;
            while(getline(MyFile, Line)) {
                clsBankClient Client = _ConvertLineToObject(Line);
                vClients.push_back(Client);
            }
            MyFile.close();
        }
        return vClients;
    }

    static void _SaveClientsDataToFile(vector<clsBankClient>& vClients) {
        fstream MyFile;
        MyFile.open("data/Clients.txt", ios::out);

        if (MyFile.is_open()) {
            string Line;

            for (clsBankClient& Client : vClients) {
                if (Client._Mode != enMode::DeleteMode) {
                    Line = _ConvertClientObjectToLine(Client);
                    MyFile << Line << endl;
                }
            }
            MyFile.close();
        }
    }

    void _Update() {
        vector<clsBankClient> vClients;
        vClients = _LoadClientsDataFromFile();

        for (clsBankClient& Client : vClients) {
            if (Client.GetAccountNumber() == _AccountNumber) {
                Client = *this;
                break;
            }
        }

        _SaveClientsDataToFile(vClients);
    }

    void _AddDataLineToFile(string DataLineObject) {
        fstream MyFile;
        MyFile.open("data/Clients.txt", ios::app);

        if(MyFile.is_open()) {
            MyFile << DataLineObject << endl;
            MyFile.close();
        }
    }

    void _AddNew() {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    static clsBankClient _EmptyObject() {
        return clsBankClient("", "", "", "", 
        enMode::EmptyMode, "", "", 0);
    }

    string _PrepareTransferLogReccord(clsBankClient AccountDestination, 
                                             double AmountTransfer,
                                             string Seperator = "#//#") {
        string Line = "";
        string LoginDate = clsDate::DateToString(clsDate::GetSystemDate());
        string LoginTime = clsDate::GetSystemTime();

        Line += LoginDate + " - " + LoginTime + Seperator;
        Line += _AccountNumber + Seperator;
        Line += AccountDestination.GetAccountNumber() + Seperator;
        Line += to_string(AmountTransfer) + Seperator;
        Line += to_string(_AccountBalance) + Seperator;
        Line += to_string(AccountDestination.GetAccountBalance()) + Seperator;
        Line += CurrentUser.GetUserName();

        return Line;
    }

    void _RegisterTransferLog(clsBankClient AccountDestination, double AmountTransfer) {
        string Line = _PrepareTransferLogReccord(AccountDestination, AmountTransfer);
        fstream MyFile;
        MyFile.open("data/TransferLog.txt", ios::app);

        if(MyFile.is_open()) {
            MyFile << Line << endl;
            MyFile.close();
        }
    }

    static _stTransferRegisterLog _ConvertLineStruct(string Line) {
        vector<string> vData = clsString::Split(Line, "#//#");
        _stTransferRegisterLog transferRegisterLog;

        transferRegisterLog._DateTime = vData[0]; 
        transferRegisterLog._SourceAccount = vData[1];
        transferRegisterLog._DestinationAccount = vData[2];
        transferRegisterLog._Amount = stod(vData[3]);
        transferRegisterLog._SourceBalance = stod(vData[4]); 
        transferRegisterLog._DestinationBalance = stod(vData[5]);
        transferRegisterLog.UserName = vData[6];

        return transferRegisterLog;
    }

    static vector<_stTransferRegisterLog> _LoadTransferRegisterDataFromFile() {
        vector<_stTransferRegisterLog> vTransferRegisterLog;
        fstream MyFile;
        MyFile.open("data/TransferLog.txt", ios::in);

        if(MyFile.is_open()) {
            string Line;
            while(getline(MyFile, Line)) {
                _stTransferRegisterLog TransferRegisterLog = _ConvertLineStruct(Line);
                vTransferRegisterLog.push_back(TransferRegisterLog);
            }
            MyFile.close();
        }
        return vTransferRegisterLog;
    }

public:

    clsBankClient(string FirstName, string LastName, string Email, string Phone, 
    enMode Mode, string AccountNumber, string PinCode, double AccountBalance)  :
    clsPerson(FirstName, LastName, Email, Phone) {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;
    }

    bool isEmpty() {
        return (_Mode == enMode::EmptyMode);
    }

    string GetAccountNumber() {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode) {
        _PinCode = PinCode;
    }

    string GetPinCode() {
        return _PinCode;
    }

    void SetAccountBalance(double AccountBalance) {
        _AccountBalance = AccountBalance;
    }

    double GetAccountBalance() {
        return _AccountBalance;
    }

    static clsBankClient Find(string AccountNumber) {
        fstream MyFile;
        MyFile.open("data/Clients.txt", ios::in);
        vector<clsBankClient> vClients;
        
        if(MyFile.is_open()) {
            string Line;

            while(getline(MyFile, Line)) {
                clsBankClient Client = _ConvertLineToObject(Line);
                if(Client.GetAccountNumber() == AccountNumber) {
                    MyFile.close();
                    return Client;
                }
                vClients.push_back(Client);
            }

            MyFile.close();
        }
        
        return _EmptyObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode) {
        clsBankClient Client = Find(AccountNumber);

        if(!Client.isEmpty() && Client.GetPinCode() == PinCode) {
            return Client;
        }

        return _EmptyObject();
    }

    static bool isClientExist(string AccountNumber) {
        clsBankClient Client = Find(AccountNumber);
        
        return (!(Client.isEmpty()));
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber) {
        return clsBankClient("", "", "", "", enMode::AddNewMode, AccountNumber, "", 0);
    }

    enum enSaveResults {enFailedEmptyObject=0, enSucceeded=1, enFailedAccountNumberExist=2};

    enSaveResults Save() {
        switch (_Mode) {
            case enMode::EmptyMode:
            {
                if(isEmpty()) {
                    return enSaveResults::enFailedEmptyObject;
                }
            }
            case enMode::UpdateMode:
            {
                _Update();
                return enSaveResults::enSucceeded;
            }

            case enMode::AddNewMode:
            {
                if(isClientExist(_AccountNumber)) {
                    return enSaveResults::enFailedAccountNumberExist;
                } else {
                    _AddNew();

                    _Mode = enMode::UpdateMode;
                    return enSaveResults::enSucceeded;
                }
            }
        }

        return enSaveResults::enFailedEmptyObject;
    }

    void DeleteClient() {
        // 1. Find The Client.
        clsBankClient Client = Find(_AccountNumber);
        
        // 2. Load The Clients Data From The File.
        vector<clsBankClient> vClients = _LoadClientsDataFromFile();
        
        // 3. Loop To The vClients And Change The Mode Of Client That You 
        // Want To Delete To : DeleteMode
        for (clsBankClient& C : vClients) {
            if(C.GetAccountNumber() == Client.GetAccountNumber()) {
                C._Mode = enMode::DeleteMode;
                break;
            }
        }

        // 4. Save The New vClients To Clients.txt Without The Client
        // That Have _Mode = DeleteMode.
        _SaveClientsDataToFile(vClients);

        // 5. Empty The Object Client.
        *this = _EmptyObject();
    }

    static vector<clsBankClient> GetClientsList() {
        return _LoadClientsDataFromFile();
    }

    static double GetTotalBalances() {
        double TotalBalances = 0;

        vector<clsBankClient> vClients = _LoadClientsDataFromFile();

        if (vClients.size() != 0) {
            for (clsBankClient Client : vClients) {
                TotalBalances += Client.GetAccountBalance();
            }
            return TotalBalances;
        } else {
            return TotalBalances;
        }
    }

    bool DepositAmmount(double DepositAmmount) {
        if (DepositAmmount > 0) {
            _AccountBalance += DepositAmmount;
            Save();
            return true;
        }
        return false;
    }

    bool WithdrawAmmount(double WithdrawAmmount) {
        if (WithdrawAmmount > 0 && WithdrawAmmount <= _AccountBalance) {
            _AccountBalance -= WithdrawAmmount;
            Save();
            return true;
        }
        return false;
    }

    bool Transfer(double Amount, clsBankClient& ClientDestination) {
        if(Amount > _AccountBalance) {
            return false;
        }

        WithdrawAmmount(Amount);
        ClientDestination.DepositAmmount(Amount);
        _RegisterTransferLog(ClientDestination, Amount);
        return true;
    }

     static vector<_stTransferRegisterLog> GetTransferRegisterLogList() {
        return _LoadTransferRegisterDataFromFile();
    }
};