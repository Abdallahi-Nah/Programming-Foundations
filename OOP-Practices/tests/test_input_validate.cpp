//ProgrammingAdvices.com
//Mohammed Abu-Hadhoud

#include <iostream>
#include "../libraries/lib/clsInputValidate.h"

int main()
{
    // isNumberBetween (int)
    cout << "int 5 in [1,10]  : " << clsInputValidate::isNumberBetween(5, 1, 10) << " (attendu 1)\n";
    cout << "int 1 in [1,10]  : " << clsInputValidate::isNumberBetween(1, 1, 10) << " (attendu 1)\n";
    cout << "int 11 in [1,10] : " << clsInputValidate::isNumberBetween(11, 1, 10) << " (attendu 0)\n";
    cout << "int 5 in [10,1]  : " << clsInputValidate::isNumberBetween(5, 10, 1) << " (attendu 0)\n";

    // isNumberBetween (double)
    cout << "double 2.5 in [1.5,3.5] : " << clsInputValidate::isNumberBetween(2.5, 1.5, 3.5) << " (attendu 1)\n";
    cout << "double 4.0 in [1.5,3.5] : " << clsInputValidate::isNumberBetween(4.0, 1.5, 3.5) << " (attendu 0)\n";

    // isDateBetween
    clsDate From(1, 1, 2022), To(31, 12, 2022);
    cout << "date 15/6/2022 : " << clsInputValidate::isDateBetween(clsDate(15, 6, 2022), From, To) << " (attendu 1)\n";
    cout << "date 1/1/2023  : " << clsInputValidate::isDateBetween(clsDate(1, 1, 2023), From, To) << " (attendu 0)\n";
    cout << "bornes inversees : " << clsInputValidate::isDateBetween(clsDate(15, 6, 2022), To, From) << " (attendu 1)\n";

    // isValideDate
    cout << "29/2/2024 valide : " << clsInputValidate::isValideDate(clsDate(29, 2, 2024)) << " (attendu 1)\n";
    cout << "29/2/2023 valide : " << clsInputValidate::isValideDate(clsDate(29, 2, 2023)) << " (attendu 0)\n";
    cout << "31/4/2023 valide : " << clsInputValidate::isValideDate(clsDate(31, 4, 2023)) << " (attendu 0)\n";

    // Lecture avec saisie utilisateur
    cout << "\nEntre un entier : ";
    int i = clsInputValidate::readIntNumber("Invalide, reessaie : ");
    cout << "Lu : " << i << endl;

    cout << "Entre un entier entre 1 et 10 : ";
    int j = clsInputValidate::readIntNumberBetween(1, 10, "Invalide, reessaie : ");
    cout << "Lu : " << j << endl;

    cout << "Entre un double : ";
    double d = clsInputValidate::readDoubleNumber("Invalide, reessaie : ");
    cout << "Lu : " << d << endl;

    cout << "Entre un double entre 1.5 et 3.5 : ";
    double e = clsInputValidate::readDoubleNumberBetween(1.5, 3.5, "Invalide, reessaie : ");
    cout << "Lu : " << e << endl;

    return 0;
}
