#pragma once
#include <cstdio>
#include <iostream>
#include "../lib/clsString.h"
#include "./clsPerson.h"
#include "../lib/clsInputValidate.h"
#include <string>
#include <vector>
#include <fstream>
#include "./clsLoginRegister.h"
#include "../lib/clsUtil.h"

class clsUser : public clsPerson {
    private:
        enum enMode  {EmptyMode = 0, UpdateMode = 1, 
        AddNewMode = 2, DeleteMode = 3};
        enMode _Mode;
        string _UserName;
        string _Password;
        int _Permissions;
        static const short _EncryptionKey = 1768;

        static clsUser _ConvertLineToUserObject(string Line) {
            vector<string> vData = clsString::Split(Line, "#//#");

            return clsUser(vData[0], vData[1], vData[2], vData[3],
            enMode::UpdateMode, vData[4], vData[5], stod(vData[6]));
        }

        static clsLoginRegister _ConvertLineToLoginRegisterObject(string Line) {
            vector<string> vData = clsString::Split(Line, "#//#");

            return clsLoginRegister(vData[0], vData[1], vData[2], stoi(vData[3]));
        }

        static string _ConvertUserObjectToLine(clsUser User, 
        string Seperator = "#//#") {
            string Line = "";

            Line += User.GetFirstName() + Seperator;
            Line += User.GetLastName() + Seperator;
            Line += User.GetEmail() + Seperator;
            Line += User.GetPhone() + Seperator;
            Line += User.GetUserName() + Seperator;
            Line += User.GetPassword() + Seperator;
            Line += to_string(User.GetPermissions());

            return Line;
        }

        static vector<clsUser> _LoadUsersDataFromFile() {
            vector<clsUser> vUsers;
            fstream MyFile;
            MyFile.open("data/Users.txt", ios::in);

            if(MyFile.is_open()) {
                string Line;
                while(getline(MyFile, Line)) {
                    clsUser User = _ConvertLineToUserObject(Line);
                    vUsers.push_back(User);
                }
                MyFile.close();
            }
            return vUsers;
        }

        static vector<clsLoginRegister> _LoadLoginRegisterDataFromFile() {
            vector<clsLoginRegister> vLoginRegister;
            fstream MyFile;
            MyFile.open("data/LoginRegister.txt", ios::in);

            if(MyFile.is_open()) {
                string Line;
                while(getline(MyFile, Line)) {
                    clsLoginRegister LoginRegister = _ConvertLineToLoginRegisterObject(Line);
                    vLoginRegister.push_back(LoginRegister);
                }
                MyFile.close();
            }
            return vLoginRegister;
        }

        static void _SaveUsersDataToFile(vector<clsUser>& vUsers) {
            fstream MyFile;
            MyFile.open("data/Users.txt", ios::out);

            if (MyFile.is_open()) {
                string Line;

                for (clsUser& User : vUsers) {
                    if (User._Mode != enMode::DeleteMode) {
                        Line = _ConvertUserObjectToLine(User);
                        MyFile << Line << endl;
                    }
                }
                MyFile.close();
            }
        }

        void _Update() {
            vector<clsUser> vUsers;
            vUsers = _LoadUsersDataFromFile();

            for (clsUser& User : vUsers) {
                if (User.GetUserName() == _UserName) {
                    SetPassword(clsUtil::EncryptText(
                GetPassword(), _EncryptionKey));
                    User = *this;
                    break;
                }
            }

            _SaveUsersDataToFile(vUsers);
        }

        void _AddDataLineToFile(string DataLineObject) {
            fstream MyFile;
            MyFile.open("data/Users.txt", ios::app);

            if(MyFile.is_open()) {
                MyFile << DataLineObject << endl;
                MyFile.close();
            }
        }

        void _AddNew() {
            SetPassword(clsUtil::EncryptText(
                GetPassword(), _EncryptionKey));
            _AddDataLineToFile(_ConvertUserObjectToLine(*this));
        }

        static clsUser _EmptyObject() {
            return clsUser("", "", "", "", 
            enMode::EmptyMode, "", "", 0);
        }

        static string _PrepareLoginReccord(clsUser User, string Seperator = "#//#") {
            string Line = "";
            string LoginDate = clsDate::DateToString(clsDate::GetSystemDate());
            string LoginTime = clsDate::GetSystemTime();

            Line += LoginDate + " - " + LoginTime + Seperator;
            Line += User.GetUserName() + Seperator;
            Line += clsUtil::EncryptText(User.GetPassword(), _EncryptionKey) + Seperator;
            Line += to_string(User.GetPermissions());

            return Line;
        }

    public:

        enum enPermissions {
            eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
            pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64,
            pLoginRegister = 128, pCurrencyExchange = 256
        };

        clsUser(string FirstName, string LastName, string Email, string Phone, 
        enMode Mode, string UserName, string Password, int Permissions)  :
        clsPerson(FirstName, LastName, Email, Phone) {
            _Mode = Mode;
            _UserName = UserName;
            _Password = Password;
            _Permissions = Permissions;
        }

        void SetUserName(string UserName) {
            _UserName = UserName;
        }

        string GetUserName() {
            return _UserName;
        }

        void SetPassword(string Password) {
            _Password = Password;
        }

        string GetPassword() {
            return _Password;
        }

        void SetPermissions(int Permissions) {
            _Permissions = Permissions;
        }

        int GetPermissions() {
            return _Permissions;
        }

        bool isEmpty() {
            return (_Mode == enMode::EmptyMode);
        }

        static clsUser Find(string UserName) {
            fstream MyFile;
            MyFile.open("data/Users.txt", ios::in);
            vector<clsUser> vUsers;
            
            if(MyFile.is_open()) {
                string Line;

                while(getline(MyFile, Line)) {
                    clsUser User = _ConvertLineToUserObject(Line);
                    if(User.GetUserName() == UserName) {
                        MyFile.close();
                        return User;
                    }
                    vUsers.push_back(User);
                }

                MyFile.close();
            }
            
            return _EmptyObject();
        }

        static clsUser Find(string UserName, string Password) {
            clsUser User = Find(UserName);
            User.SetPassword(clsUtil::DecryptText(
                User.GetPassword(), clsUser::_EncryptionKey));
            if(!User.isEmpty() && User.GetPassword() == Password) {
                return User;
            }

            return _EmptyObject();
        }

        static bool isUserExist(string UserName) {
            clsUser User = Find(UserName);
            
            return (!(User.isEmpty()));
        }

        static clsUser GetAddNewUserObject(string UserName) {
            return clsUser("", "", "", "", enMode::AddNewMode, UserName, "", -1);
        }

        enum enSaveResults {enFailedEmptyObject=0, enSucceeded=1, enFailedUserNameExist=2};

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
                    if(isUserExist(_UserName)) {
                        return enSaveResults::enFailedUserNameExist;
                    } else {
                        _AddNew();

                        _Mode = enMode::UpdateMode;
                        return enSaveResults::enSucceeded;
                    }
                }
            }

            return enSaveResults::enFailedEmptyObject;
        }

        void DeleteUser() {
            // 1. Find The User.
            clsUser User = Find(_UserName);
            
            // 2. Load The Users Data From The File.
            vector<clsUser> vUsers = _LoadUsersDataFromFile();
            
            // 3. Loop To The vUsers And Change The Mode Of User That You 
            // Want To Delete To : DeleteMode
            for (clsUser& U : vUsers) {
                if(U.GetUserName() == User.GetUserName()) {
                    U._Mode = enMode::DeleteMode;
                    break;
                }
            }

            // 4. Save The New vUsers To Users.txt Without The User
            // That Have _Mode = DeleteMode.
            _SaveUsersDataToFile(vUsers);

            // 5. Empty The Object User.
            *this = _EmptyObject();
        }

        static vector<clsUser> GetUsersList() {
            return _LoadUsersDataFromFile();
        }

        static void LoginRegister(clsUser User) {
            string Line = _PrepareLoginReccord(User);
            fstream MyFile;
            MyFile.open("data/LoginRegister.txt", ios::app);

            if(MyFile.is_open()) {
                MyFile << Line << endl;
                MyFile.close();
            }
        }

        static vector<clsLoginRegister> GetLoginRegisterUsersList() {
            return _LoadLoginRegisterDataFromFile();
        }
};