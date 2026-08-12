#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsString.h"  
#include "clsUtil.h"   
#include"Global.h"
using namespace std;

class clsBook {
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _BookID;
    string _Title;
    string _Author;
    string _LibraryName;
    string _Edition;
     string _Barrowedby;
    static clsBook _convertto_object(string line, string sep = "|") {
        vector<string> v = clsString::Split(line, sep);
        // Ensure vector has enough elements
        while (v.size() < 5) v.push_back("");
        return clsBook(
            enMode::UpdateMode,
            v[0], // BookID
            v[1], // Title
            v[2], // Author
            v[3], // LibraryName
            v[4]  // Edition
        );
    }
    
    static clsBook _convertto_object_Rig(string line, string sep = "|") {
        vector<string> v = clsString::Split(line, sep);
        // Ensure vector has enough elements
        while (v.size() < 3) v.push_back("");
        return clsBook(
            enMode::UpdateMode,
            v[0],                // BookID
            "",                  // Title (missing)
            v[2],                // Author if exists
            "",                  // LibraryName
            ""                   // Edition
        );
    }

    string _PreparebaarowbookLogRecord(string bookname,
        string UserName, string Seperator = "|")
    {
        string TransferLogRecord = "";
        TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
        TransferLogRecord += bookname + Seperator;
        TransferLogRecord += UserName + Seperator;
        return TransferLogRecord;
    }
    static string _convertto_line(const clsBook& book, string sep = "|") {
        return book._BookID + sep +
            book._Title + sep +
            book._Author + sep +
            book._LibraryName + sep +
            book._Edition ;
    }


    static vector<clsBook> _LoadFromFile(string filename = "Books.txt") {
        vector<clsBook> books;
        fstream file(filename, ios::in);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (line.length() > 0)
                    books.push_back(_convertto_object(line));
            }
            file.close();
        }
        return books;
    }

    static void _SaveDataToFile(const vector<clsBook>& books, string filename = "Books.txt") {
        fstream file(filename, ios::out);
        if (file.is_open()) {
            for (auto& book : books) {
                file << _convertto_line(book) << "\n";
            }
            file.close();
        }
    }

    void _Update() {
        vector<clsBook> books = _LoadFromFile();
        for (clsBook& book : books) {
            if (book.BookID == this->_BookID) {
                book = *this;
                break;
            }
        }
        _SaveDataToFile(books);
    }
    static vector<clsBook> _LoadbaarwedFromFile(string filename = "Rigster.txt") {
        vector<clsBook> books;
        fstream file(filename, ios::in);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (line.length() > 0)
                    books.push_back(_convertto_object_Rig(line));
            }
            file.close();
        }
        return books;
    }

    void AddNew() {
        fstream file("Books.txt", ios::app);
        if (file.is_open()) {
            file << _convertto_line(*this) << "\n";
            file.close();
        }
    }
     void _SavebarrowedbookToFile(string bookname, string account)
    {

        fstream MyFile;
        MyFile.open("Rigster.txt", ios::app);

        string DataLine;

        if (MyFile.is_open())
        {

            DataLine = _PreparebaarowbookLogRecord(bookname, account);
            MyFile << DataLine << endl;


            MyFile.close();

        }
    }
public:
    clsBook(enMode mode = EmptyMode,
        string BookID = "",
        string Title = "",
        string Author = "",
        string LibraryName = "",
        string Edition = "")
    {
        _Mode = mode;
        _BookID = BookID;
        _Title = Title;
        _Author = Author;
        _LibraryName = LibraryName;
        _Edition = Edition;
    }
    clsBook(enMode mode, string BookID, string Title, string Author) {
        _Mode = mode;
        _BookID = BookID;     // ???????
        _Title = Title;       // ??? ??????
        _Author = Author;     // ??? ????????
        _LibraryName = "";
        _Edition = "";
    }


    void SetBarrowedBy(string username) {
        _Barrowedby = username;
    }

    string GetBarrowedBy() const {
        return _Barrowedby;
    }
    string GetBookID() const { return _BookID; }
    void SetBookID(const string& val) { _BookID = val; }
    __declspec(property(get = GetBookID, put = SetBookID)) string BookID;

    string GetTitle() const { return _Title; }
    void SetTitle(const string& val) { _Title = val; }
    __declspec(property(get = GetTitle, put = SetTitle)) string Title;

    string GetAuthor() const { return _Author; }
    void SetAuthor(const string& val) { _Author = val; }
    __declspec(property(get = GetAuthor, put = SetAuthor)) string Author;

    string GetLibraryName() const { return _LibraryName; }
    void SetLibraryName(const string& val) { _LibraryName = val; }
    __declspec(property(get = GetLibraryName, put = SetLibraryName)) string LibraryName;

    string GetEdition() const { return _Edition; }
    void SetEdition(const string& val) { _Edition = val; }
    __declspec(property(get = GetEdition, put = SetEdition)) string Edition;


    bool IsEmpty() const {
        return _Mode == EmptyMode;
    }

    static clsBook GetEmpty() {
        return clsBook(EmptyMode);
    }

    static clsBook Find(string Title) {
        vector<clsBook> books = _LoadFromFile();
        for (auto& book : books) {
            if (book.Title == Title) {
                return book;
            }
        }
        return GetEmpty();
    }
    static clsBook FindbyAuthor(string author) {
        vector<clsBook> books = _LoadFromFile();
        for (auto& book : books) {
            if (book.Author == author) {
                return book;
            }
        }
        return GetEmpty();
    }

    static bool IsBookExist(string& Tiltle) {
        return !Find(Tiltle).IsEmpty();
    }

   
    void barrowbooktofil(string bookname, string account)
    {
        _SavebarrowedbookToFile(bookname, account);
    }
    static vector<clsBook> bookList()
    {
       return _LoadFromFile();
    }
    static vector<clsBook> baarowedbookList()
    {
        return _LoadbaarwedFromFile();
    }
    enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1, svFailedBookExists = 2 };

    enSaveResults Save() {
        switch (_Mode) {
        case EmptyMode:
            return svFailedEmptyObject;

        case UpdateMode:
            _Update();
            return svSucceeded;

        case AddNewMode:
            if (IsBookExist(_Title)) {
                return svFailedBookExists;
            }
            AddNew();
            return svSucceeded;

        default:
            return svFailedEmptyObject;
        }
    }
};
