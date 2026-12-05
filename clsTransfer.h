#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransfer : protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

    static string _ReadAccountNumber(string message)
    {
        string AccountNumber = "";
        cout << message;
        cin >> AccountNumber;
        return AccountNumber;
    }

public:

    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\t   Transfer Screen");

        // Transfer From
        string AccountNumber1 = _ReadAccountNumber("\nPlease enter Account Number to Transfer from: ");
        while (!clsBankClient::IsClientExist(AccountNumber1))
        {
            cout << "\nClient with [" << AccountNumber1 << "] does not exist.\n";
            AccountNumber1 = _ReadAccountNumber("\nPlease enter Account Number to Transfer from: ");
        }
        clsBankClient Client1 = clsBankClient::Find(AccountNumber1);
        _PrintClient(Client1);

        // Transfer To
        string AccountNumber2 = _ReadAccountNumber("\nPlease enter Account Number to Transfer to: ");
        while (AccountNumber1 == AccountNumber2 || !clsBankClient::IsClientExist(AccountNumber2))
        {
            if (AccountNumber1 == AccountNumber2)
                cout << "\nClient with [" << AccountNumber2 << "] is the same with Transfer from Account Number\n";

            else if (!clsBankClient::IsClientExist(AccountNumber2))
                cout << "\nClient with [" << AccountNumber2 << "] does not exist.\n";

            AccountNumber2 = _ReadAccountNumber("\nPlease enter another Account Number to Transfer to: ");
        }
        clsBankClient Client2 = clsBankClient::Find(AccountNumber2);
        _PrintClient(Client2);

        // Validation

        double Amount = 0;
        cout << "\nEnter Transfer Amount: ";
        Amount = clsInputValidate::ReadDblNumber();

        while (Amount > Client1.AccountBalance)
        {
            cout << "\nAmount Exceeds the Available Balance, Enter Another Amount: ";
            Amount = clsInputValidate::ReadDblNumber();
        }
        
        cout << "\nAre you sure you want to perform this operation? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            Client1.Transfer(Amount, false);
            Client2.Transfer(Amount, true);
            cout << "\nAmount Deposited Successfully.\n";

            
            clsUser::TransferLogin(Client1, Client2, Amount, CurrentUser.UserName);
            _PrintClient(Client1);
            _PrintClient(Client2);
            
        }
        else
        {
            cout << "\nOperation was Cancelled.\n";
        }
        
    }

};
