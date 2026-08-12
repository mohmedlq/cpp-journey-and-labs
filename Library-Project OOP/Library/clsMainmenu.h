#include"Global.h"
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include"clsLibrary.h"
#include"clsListbooks.h"
#include"clsbarrowbook.h"
#include"clsbarrowedbooklist.h"
using namespace std;
class clsMainScreen :protected clsScreen
{

private:
	enum enMainselctione
	{
		librarybooks=1,borrowbook=2,returnbook=3, ListBorrowedBooks=4,exit=5
	};
    static short _ReadMainMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 10? ");
        return Choice;
    }

   
    static  void _GoBackToMainMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
        system("pause>0");
        Showmainmenu();
    }

    static void _Showallbooks()
    {
        clsListbooksScreen::ShowBooksList();
    }

    static void _borrow_book()
    {
        clsBarrow::showFindUser();
    }

    static void _return_book()
    {
        cout << "soon";
    }

    static void _List_Borrowed_Books()
    {
        clsListbarrowedbooksScreen::ShowBooksList();
    }

    static void _Exit()
    {
        CurrentUser=clsPerson::Find("", "");
    }
    static void slection(enMainselctione Main)
    {
        switch (Main)
        {
        case clsMainScreen::librarybooks:
            system("cls");
            _Showallbooks();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::borrowbook:
            system("cls");
            _borrow_book();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::returnbook:
            system("cls");
            _Showallbooks();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::ListBorrowedBooks:
            system("cls");
            _List_Borrowed_Books();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::exit:
            system("cls");
            _Exit();
            break;
        default:
            break;
        }
    }

public:

  static  void Showmainmenu()
    {
        system("cls");
        _DrawScreenHeader("\t  Main Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\      Main Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show library books List.\n";
        cout << setw(37) << left << "" << "\t[2] borrowbook.\n";
        cout << setw(37) << left << "" << "\t[3] return book.\n";
        cout << setw(37) << left << "" << "\t[4] List Borrowed Books.\n";
        cout << setw(37) << left << "" << "\t[5] exit.\n";
        slection((enMainselctione)_ReadMainMenueOption());
    }

};