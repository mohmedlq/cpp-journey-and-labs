#pragma once
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include"clsLibrary.h"
#include "Global.h"
#include"clsMainmenu.h"
using namespace std;
class clsLogin :protected clsScreen
{
private:

	static void _login()
	{
		bool login = false;
		string password, username;
		short counter = 3;

        do
        {
            cout << "\nEnter Username: ";
            cin >> username;

            cout << "Enter Password: ";
            cin >> password;

            CurrentUser = clsPerson::Find(username, password);
            login = CurrentUser.IsEmpty();

            if (login)
            {
                counter--;

                cout << "\nInvalid username or password!";
                cout << "\nYou will be blocked after " << counter << " more tries.\n";

                if (counter == 0)
                {
                    system("cls");
                    cout << "\nYou are blocked because you hit the login attempt limit.\n";
                    exit(0);
                }
            }

        } while (login);

		system("cls");
        clsMainScreen::Showmainmenu();
	}


public:
	static void Login()
	{
		system("cls");
		_DrawScreenHeader("\tlog in screen ");
		_login();
	}
};