#pragma once
#include <iostream>
#include <string>
#include "clsString.h"
#include <vector>
#include <fstream>
#include"clsUtil.h"
using namespace std;

class clsPerson {
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _Name;
    string _LastName;
    string _Username;
    string _Password;
    string _Email;
    string _Phone;



    static clsPerson _convertto_object(string line, string sep = "|")
    {
        vector<string>vfile;
        vfile = clsString::Split(line, sep);

        return clsPerson(enMode::UpdateMode,
            vfile[0], // Name
            vfile[1], // LastName
            vfile[2], // Email
            vfile[3], // Phone
            vfile[4], // Username
            vfile[5]  // Password
        
        );
    }

    static string converttoline(clsPerson P, string sep = "|")
    {
        string stClientRecord = "";
        stClientRecord += P.Name + sep;
        stClientRecord += P.LastName + sep;
        stClientRecord += P.Username + sep;
        stClientRecord += clsUtil::EncryptText(P.Password) + sep;
        return stClientRecord;
    }

    static vector<clsPerson> _Loadfromfile()
    {
        vector <clsPerson> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line = "";
            while (getline(MyFile, Line))
            {
                clsPerson P = _convertto_object(Line);
                vClients.push_back(P);
            }
        }

    }
    static vector<clsPerson> _Loadbookfromfile()
    {
        vector <clsPerson> vClients;

        fstream MyFile;
        MyFile.open("book.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line = "";
            while (getline(MyFile, Line))
            {
                clsPerson P = _convertto_object(Line);
                vClients.push_back(P);
            }
        }

    }
    static void _SaveCleintsDataToFile(vector <clsPerson> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsPerson C : vClients)
            {
                DataLine = converttoline(C);
                MyFile << DataLine << endl;
            }

            MyFile.close();

        }

    }

    void _Update()
    {
        vector<clsPerson>l;
        l = _Loadfromfile();
        for (clsPerson& c : l)
        {
            if (c.GetUsername() == GetUsername())
            {
                c = *this;
                break;
            }
        }
        _SaveCleintsDataToFile(l);
    }

    void addnew()
    {
        _AddDataLineToFile(converttoline(*this));
    }
    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    static clsPerson getempty()
    {
        return clsPerson(enMode::EmptyMode, "", "", "", "","","");
    }

public:
    clsPerson(enMode Mode, string Name, string LastName, string Email, string Phone, string Username, string Password)
    {
        _Mode = Mode;
        _Name = Name;
        _LastName = LastName;
        _Email = Email;
        _Phone = Phone;
        _Username = Username;
        _Password = Password;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    void SetName(string name) { _Name = name; }
    string GetName() const { return _Name; }
    __declspec(property(get = GetName, put = SetName)) string Name;

    void SetUsername(string username) { _Username = username; }
    string GetUsername() const { return _Username; }
    __declspec(property(get = GetUsername, put = SetUsername)) string Username;

    void SetPassword(string password) { _Password = password; }
    string GetPassword() const { return _Password; }
    __declspec(property(get = GetPassword, put = SetPassword)) string Password;

    void SetLastName(const string& lastName) {
        _LastName = lastName;
    }

    string GetLastName() const {
        return _LastName;
    }

    __declspec(property(get = GetLastName, put = SetLastName)) string LastName;

    string GetEmail() const { return _Email; }
    string GetPhone() const { return _Phone; }

    void SetEmail(const string& Email) { _Email = Email; }
    void SetPhone(const string& Phone) { _Phone = Phone; }
    __declspec(property(get = GetEmail, put = SetEmail)) string Email;
    __declspec(property(get = GetPhone, put = SetPhone)) string Phone;

    static clsPerson Find(string Account, string Password)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line = "";
            while (getline(MyFile, Line))
            {
                clsPerson P = _convertto_object(Line);
                if (P.GetUsername() == Account && P.GetPassword() == Password)
                {
                    MyFile.close();
                    return P;
                }
            }
            MyFile.close();

        }
        return getempty();
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };
    enSaveResults save()
    {
        switch (_Mode)
        {
        case clsPerson::EmptyMode:
            enSaveResults::svFaildEmptyObject;
            break;
        case clsPerson::UpdateMode:
            _Update();
            enSaveResults::svSucceeded;
            break;
        case clsPerson::AddNewMode:
            addnew();
            enSaveResults::svSucceeded;
            break;
        default:
            break;
        }
    }
    clsPerson addnewuser(string account)
    {
        return clsPerson(enMode::AddNewMode, "", "", account, "","","");
    }
    static bool IsUserExist(string UserName, string password)
    {

        clsPerson User = clsPerson::Find(UserName, password);
        return (!User.IsEmpty());
    }
    vector<clsPerson>showallbooks()
    {
        return _Loadbookfromfile();
    }

};

class clsLibrary
{
};
