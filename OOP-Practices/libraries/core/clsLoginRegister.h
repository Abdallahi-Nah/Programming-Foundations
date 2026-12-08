#pragma once
using namespace std;
#include <iostream>

class clsLoginRegister {
    private:
        string _DateTimeLog;
        string _UserName;
        string _Password;
        int _Permissions;

    public:

        clsLoginRegister(string DateTimeLog, string UserName, string Password, int Permissions) {
            _DateTimeLog = DateTimeLog;
            _UserName = UserName;
            _Password = Password;
            _Permissions = Permissions;
        }

        void SetDateTimeLog(string DateTimeLog) {
            _DateTimeLog = DateTimeLog;
        }

        string GetDateTimeLog() {
            return _DateTimeLog;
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
};