#pragma once
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include"clsbook.h"
class clsListbooksScreen :protected clsScreen
{

private:

    static void _PrintBookRecordLine(const clsBook& book)
    {
        cout << "| " << setw(30) << left << book.Title;
        cout << "| " << setw(20) << left << book.Author;
        cout << "| " << setw(25) << left << book.LibraryName;
        cout << "| " << setw(10) << left << book.Edition;
        cout << "|\n";
    }

public:

    static void ShowBooksList()
    {
        vector<clsBook> vBooks = clsBook::bookList();

        string Title = "\t   Book List Screen";
        string SubTitle = "\t  Total (" + to_string(vBooks.size()) + ") Book(s) Available";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n\t" << string(100, '_') << "\n";
        cout << "| " << setw(30) << left << "Book Title";
        cout << "| " << setw(20) << left << "Author";
        cout << "| " << setw(25) << left << "Library Name";
        cout << "| " << setw(10) << left << "Edition";
        cout << "|\n";
        cout << "\t" << string(100, '_') << "\n";

        if (vBooks.empty())
        {
            cout << "\n\t  No books available in the system.\n";
        }
        else
        {
            for (const clsBook& book : vBooks)
            {
                cout << "\t";
                _PrintBookRecordLine(book);
            }
        }

        cout << "\t" << string(100, '_') << "\n";
    }
};

