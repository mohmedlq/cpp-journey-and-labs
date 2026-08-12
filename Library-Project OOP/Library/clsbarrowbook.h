#pragma once
#include <iostream>
#include "clsScreen.h"
#include"clsbook.h"
#include "clsInputValidate.h"
#include <iomanip>
#include"clsLibrary.h"
#include"Global.h"
using namespace std;


class clsBarrow :protected clsScreen
{
private:
private:
    static void _PrintBook(clsBook book)
    {
        cout << "\nBook Card:";
        cout << "\n___________________";
        cout << "\nAuthor Name   : " << book.Author;
        cout << "\nBook Name     : " << book.Title;
        cout << "\nLibrary       : " << book.LibraryName;
        cout << "\nEdition       : " << book.Edition;
        cout << "\n___________________\n";

    }
    static void _ShowResults(clsBook book)
    {
        if (!book.IsEmpty())
        {
            cout << "\nBook Found :-)\n";
            _PrintBook(book);
        }
        else
        {
            cout << "\nBook Was not Found :-(\n";
        }
    }
public:
    static void showFindUser()
    {
        _DrawScreenHeader(" show barrow book Screen");

        cout << "\n Find book By book name[1] or autohr[2]\n";
        short Answer = 1;
        cin >> Answer;
        if (Answer == 1)
        {
            string Bookname;
            cout << "\n Enter Book Name :";
            Bookname = clsInputValidate::ReadString();
            clsBook book=clsBook::Find(Bookname);
            system("cls");
            _ShowResults(book);
            book.barrowbooktofil(CurrentUser.Name, Bookname);
            cout << "\nBook Added to Your Library\n";
        }
        else
        {
            string Authorname;
            cout << "\n Enter Author Name :";
            Authorname = clsInputValidate::ReadString();
            clsBook book = clsBook::FindbyAuthor(Authorname);
            system("cls");
            _ShowResults(book);
           
        }
        
    }
};