#pragma once
#include <iostream>
#include <cstdlib>
using namespace std;
#include <string>

class clsScreen {
    protected:
        static void _WaitForEnter(string message = 
        "\n\t\t\t\tPress Enter To Go Back To Main Menue Screen...") {
            cout << message;
            cin.ignore();
            cin.get();
            
        }
};