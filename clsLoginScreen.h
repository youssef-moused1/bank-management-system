#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"

class clsLoginScreen :protected clsScreen
{

private:

    static bool _Login()
    {
        bool LoginFaild = false;

        string Username, Password;
        short Trails = 3;

        do
        {
            if (LoginFaild)
            {
                cout << "\nInvlaid Username/Password!\n";
                Trails--;
                cout << "You Have " << Trails << " Trails To Login.\n\n";
            }
            if (Trails == 0)
            {
                cout << "You Are Locked After 3 Faild Trails.\n\n";
                return false;
            }

            cout << "Enter Username? ";
            cin >> Username;

            cout << "Enter Password? ";
            cin >> Password;

            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

        } while (LoginFaild);

        clsUser::RegisterLogin(clsUser::ConverLoginRegisterObjectToLine(CurrentUser));

        clsMainScreen::ShowMainMenue();

    }

public:

    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t    Login Screen");
        return _Login();
    }

};
