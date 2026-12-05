#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include <iomanip>
#include <vector>
#include <cctype>
#include "clsInputValidate.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\nCurrency Card:\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$) = : " << Currency.Rate();
        cout << "\n_____________________________\n";
    }

    static clsCurrency _GetCurrency(const string& Message)
    {
        string CurrencyCode;
        cout << Message << endl;
        cin >> CurrencyCode;

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCode Not Found, Please Enter another Code: \n";
            cin >> CurrencyCode;
        }

        return clsCurrency::FindByCode(CurrencyCode);
    }

    static float _ReadAmount()
    {
        cout << "\nEnter Amount To Exchange: ";
        float Amount = clsInputValidate::ReadFloatNumber();

        while (Amount <= 0)
        {
            cout << "Amount must be greater than 0, Enter again: ";
            Amount = clsInputValidate::ReadFloatNumber();
        }

        return Amount;
    }

    static void _PrintCalculationResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        cout << "\nConvert From\n";
        _PrintCurrency(Currency1);

        float AmountInUSD = Amount / Currency1.Rate();

        cout << Amount << " " << Currency1.CurrencyCode() << " = "
            << AmountInUSD << " USD\n";

        if (Currency2.CurrencyCode() == "USD")
        {
            return;
        }

        cout << "\nConvert From USD to: \n";
        cout << "To\n";
        _PrintCurrency(Currency2);

        float AmountInCurrency2 = AmountInUSD * Currency2.Rate();

        cout << Amount << " " << Currency1.CurrencyCode() << " = "
            << AmountInCurrency2 << " " << Currency2.CurrencyCode() << endl;
    }

public:

    static void ShowCurrencyCalculatorScreen()
    {
        char Continue = 'y';

        while (Continue == 'y' || Continue == 'Y')
        {
            system("cls");
            _DrawScreenHeader("\tCalculator Currency Screen");

            clsCurrency Currency1 = _GetCurrency("Please Enter Currency1 Code: ");
            clsCurrency Currency2 = _GetCurrency("\nPlease Enter Currency2 Code: ");
            float Amount = _ReadAmount();

            _PrintCalculationResults(Amount, Currency1, Currency2);

            cout << "\nDo you want to perform another calculation? y/n? ";
            cin >> Continue;
        }
    }

};
