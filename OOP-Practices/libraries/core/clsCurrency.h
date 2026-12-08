#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "../lib/clsString.h"

class clsCurrency {
    private:
        enum enMode {_EmptyMode = 0, _UpdateMode = 1};
        enMode _Mode;
        string _CountryName;
        string _CurrencyCode;
        string _CurrencyName;
        double _CurrencyRate;

        static clsCurrency _EmptyObject() {
            return clsCurrency(enMode::_EmptyMode, "", "", "", 0);
        }

        static clsCurrency _ConvertLineToObject(string Line) {
            vector<string> vData = clsString::Split(Line, "#//#");

            return clsCurrency(enMode::_UpdateMode, vData[0], 
            vData[1], vData[2], stod(vData[3]));
        }

        static string _ConvertCurrencyObjectToLine(clsCurrency Currency, 
        string Seperator = "#//#") {
            string Line = "";

            Line += Currency.GetCountryName() + Seperator;
            Line += Currency.GetCurrencyCode() + Seperator;
            Line += Currency.GetCurrencyName() + Seperator;
            Line += to_string(Currency.GetCurrencyRate());

            return Line;
        }

        static void _SaveCurrenciesDataToFile(vector<clsCurrency>& vCurrencies) {
            fstream MyFile;
            MyFile.open("data/Currencies.txt", ios::out);

            if (MyFile.is_open()) {
                string Line;

                for (clsCurrency& Currency : vCurrencies) {
                    Line = _ConvertCurrencyObjectToLine(Currency);
                    MyFile << Line << endl;
                }
                MyFile.close();
            }
        }

        static vector<clsCurrency> _LoadCurrenciesDataFromFile() {
            vector<clsCurrency> vCurrencies;
            fstream MyFile;
            MyFile.open("data/Currencies.txt", ios::in);

            if(MyFile.is_open()) {
                string Line;
                while(getline(MyFile, Line)) {
                    clsCurrency Currency = _ConvertLineToObject(Line);
                    vCurrencies.push_back(Currency);
                }
                MyFile.close();
            }
            return vCurrencies;
        }

        void _Update() {
            vector<clsCurrency> vCurrencies;
            vCurrencies = _LoadCurrenciesDataFromFile();

            for (clsCurrency& Currency : vCurrencies) {
                if (Currency.GetCurrencyCode() == _CurrencyCode) {
                    Currency = *this;
                    break;
                }
            }

            _SaveCurrenciesDataToFile(vCurrencies);
        }

    public:
        clsCurrency(
            enMode Mode,
            string CountryName,
            string CurrencyCode,
            string CurrencyName, 
            double CurrencyRate) {
            _Mode = Mode;
            _CountryName = CountryName;
            _CurrencyCode = CurrencyCode;
            _CurrencyName = CurrencyName;
            _CurrencyRate = CurrencyRate;
        }

        string GetCountryName() {
            return _CountryName;
        }

        string GetCurrencyCode() {
            return _CurrencyCode;
        }

        string GetCurrencyName() {
            return _CurrencyName;
        }

        void UpdateCurrencyRate(double CurrencyRate) {
            _CurrencyRate = CurrencyRate;
            _Update();
        }

        double GetCurrencyRate() {
            return _CurrencyRate;
        }

        bool IsEmpty() {
            return (_Mode == enMode::_EmptyMode);
        } 

        static clsCurrency FindByCode(string CurrencyCode) {
            CurrencyCode = clsString::UpperAllString(CurrencyCode);
            
            fstream MyFile;
            MyFile.open("data/Currencies.txt", ios::in);
            vector<clsCurrency> vCurrencies;
            
            if(MyFile.is_open()) {
                string Line;

                while(getline(MyFile, Line)) {
                    clsCurrency Currency = _ConvertLineToObject(Line);
                    if(Currency.GetCurrencyCode() == CurrencyCode) {
                        MyFile.close();
                        return Currency;
                    }
                    vCurrencies.push_back(Currency);
                }

                MyFile.close();
            }
            
            return _EmptyObject();
        }

        static clsCurrency FindByCountry(string CountryName) {
            CountryName = clsString::UpperAllString(CountryName);
            
            fstream MyFile;
            MyFile.open("data/Currencies.txt", ios::in);
            vector<clsCurrency> vCurrencies;
            
            if(MyFile.is_open()) {
                string Line;

                while(getline(MyFile, Line)) {
                    clsCurrency Currency = _ConvertLineToObject(Line);
                    if(clsString::UpperAllString(Currency.GetCountryName()) == CountryName) {
                        MyFile.close();
                        return Currency;
                    }
                    vCurrencies.push_back(Currency);
                }

                MyFile.close();
            }
            
            return _EmptyObject();
        }

        static bool IsCurrencyExist(string CurrencyCode) {
            return (!FindByCode(CurrencyCode).IsEmpty());
        }

        static vector<clsCurrency> GetCurrenciesList() {
            return _LoadCurrenciesDataFromFile();
        }

        double ConvertToUSD(double amount) {
            double AmountInUSD = amount / GetCurrencyRate();
            return AmountInUSD;
        }

        double ConvertFromUSD(double amount) {
            double result = amount * GetCurrencyRate();
            return result;
        }
};