#pragma once

#include <cstdio>
#include <iostream>
#include <limits>
#include <string>
#include "./clsDate.h"

using namespace std;

class clsInputValidate {

    public:

        template<typename T> T sum(T v1, T v2) {
            return v1 + v2;
        }

        template<typename T> static bool isNumberBetween(T searchNumber, T from, T to) {
            if (from > to) {
                return false;
            }
            return (searchNumber >= from && searchNumber <= to);
        }

        static bool isNumberBetween(int searchNumber, int from, int to) {
            if (from > to) {
                return false;
            }
            return (searchNumber >= from && searchNumber <= to);
        }

        static bool isNumberBetween(double searchNumber, double from, double to) {
            if (from > to) {
                return false;
            }
            return (searchNumber >= from && searchNumber <= to);
        }

        static bool isDateBetween(clsDate dateSearch, clsDate dateFrom, clsDate dateTo) {
            if(!clsDate::IsDate1BeforeDate2(dateFrom, dateTo)) {
                clsDate::SwapDates(dateFrom, dateTo);
            }
            return ((!clsDate::IsDate1BeforeDate2(dateSearch, dateFrom) && !clsDate::IsDate1AfterDate2(dateSearch, dateTo)));
        }

        template<typename T> static T readNumber(string message) {
            T number;
            while(!(cin >> number)) {
                cout << message;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            return number;
        }

        static int readIntNumber(string message) {
            int number;
            while(!(cin >> number)) {
                cout << message;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            return number;
        }

        template<typename T> static T readNumber() {
            T number;
            while(!(cin >> number)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            return number;
        }

        static int readIntNumber() {
            int number;
            while(!(cin >> number)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            return number;
        }

        template<typename T> static T readNumberBetween(T from, T to, string message) {
            T number = readNumber<T>(message);

            while(!isNumberBetween(number, from, to)) {
                number = readIntNumber(message);
            }
            return number;
        }

        static int readIntNumberBetween(int from, int to, string message) {
            int number = readIntNumber(message);

            while(!isNumberBetween(number, from, to)) {
                number = readIntNumber(message);
            }
            return number;
        }

        static double readDoubleNumber(string message) {
            double number;
            cout << message;
            while(!(cin >> number)) {
                cout << message;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            return number;
        }

        static double readDouble() {
            double number;
            while(!(cin >> number)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            return number;
        }

        static double readDoubleNumberBetween(double from, double to, string message) {
            double number = readDoubleNumber(message);

            while(!isNumberBetween(number, from, to)) {
                number = readDoubleNumber(message);
            }
            return number;
        }

        static string readString(string message) {
            string inputString;
            cout << message;
            while(!getline(cin >> ws, inputString)) {
                if(cin.eof()) break;
                cout << message;
                cin.clear();
            }
            return inputString;
        }

        static string readString() {
            string S = "";
            getline(cin >> ws, S);
            return S;
        }

        static bool isValideDate(clsDate date) {
            return clsDate::IsValidDate(date);
        }
};