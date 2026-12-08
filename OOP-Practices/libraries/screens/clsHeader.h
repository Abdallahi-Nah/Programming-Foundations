#pragma once
using namespace std;
#include <iostream>
#include "../core/Global.h"
#include "../lib/clsDate.h"

class clsHeader {

    public: 
        static void PrintHeader(string title, string subTitle = "Main Menue") {
            cout <<  "\t\t\t\t-----------------------------------------\n";
            cout << "\n\t\t\t\t\t\t" << title << "\n\n";
            cout <<  "\t\t\t\t-----------------------------------------\n";
            cout << "\n\t\t\t==========================================================\n";
            cout << "\n\t\t\t\t\t\t" << subTitle << "\n";
            cout << "\n\t\t\t==========================================================\n";
            cout << "\n\t\t\tUser: " << CurrentUser.GetUserName() << "\n";
            cout << "\n\t\t\tDate: " << clsDate::DateToString(clsDate::GetSystemDate()) << "\n";
            cout << "\n\t\t\tTime: " << clsDate::GetSystemTime() << "\n";
            cout << "\n\t\t\t==========================================================\n";
        } 
};