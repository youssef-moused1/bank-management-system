#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>

class clsTransferLog :protected clsScreen
{

private:
    static void _PrintLoginTransferRecordLine(clsUser::stLoginTransferRecord LoginTransferRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(23) << left << LoginTransferRecord.DateTime;
        cout << "| " << setw(8) << left << LoginTransferRecord.SAccount;
        cout << "| " << setw(8) << left << LoginTransferRecord.DAccount;
        cout << "| " << setw(8) << left << LoginTransferRecord.Amount;
        cout << "| " << setw(10) << left << LoginTransferRecord.SBalance;
        cout << "| " << setw(10) << left << LoginTransferRecord.DBalance;
        cout << "| " << setw(8) << left << LoginTransferRecord.User;

    }

public:

    static void ShowTransferLogScreen()
    {
        vector <clsUser::stLoginTransferRecord> vLoginTransferRecord = clsUser::GetLoginTransferList();

        string Title = "\t  Login Transfer List Screen";
        string SubTitle = "\t    (" + to_string(vLoginTransferRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "s.Acct";
        cout << "| " << left << setw(8) << "d.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8) << "User";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        if (vLoginTransferRecord.size() == 0)
            cout << "\t\t\t\tNo Users Available In the System!";
        else

            for (clsUser::stLoginTransferRecord Record : vLoginTransferRecord)
            {

                _PrintLoginTransferRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;
    }

};
