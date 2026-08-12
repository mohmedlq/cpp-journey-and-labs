#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cstdlib>

using namespace std;

class BankOneOldProject
{
public:
    struct Client
    {
        string AccountNumber;
        string PinCode;
        string Name;
        string Phone;
        double Balance;
    };

private:
    vector<Client> _clients;

    int ShowMainMenu()
    {
        cout << "          Welcome to My Bank System      " << endl;
        cout << "====================================================" << endl;
        cout << "[ 1 ] Show All Clients" << endl;
        cout << "[ 2 ] Add New Client" << endl;
        cout << "[ 3 ] Delete Client" << endl;
        cout << "[ 4 ] Update Client" << endl;
        cout << "[ 5 ] Deposit" << endl;
        cout << "[ 6 ] Withdraw" << endl;
        cout << "[ 7 ] Search" << endl;
        cout << "[ 8 ] Exit" << endl;
        cout << "====================================================" << endl;
        cout << "Choose option:" << endl;

        int choice;
        cin >> choice;
        return choice;
    }

    void AddNewClient()
    {
        Client p;
        cout << "Please enter your Full Name:" << endl;
        cin.ignore();
        getline(cin, p.Name);
        cout << "Please enter Account Number:" << endl;
        cin >> p.AccountNumber;
        cout << "Please enter your Phone Number:" << endl;
        cin >> p.Phone;
        cout << "Please enter a PIN code:" << endl;
        cin >> p.PinCode;
        cout << "Please enter your Balance:" << endl;
        cin >> p.Balance;

        _clients.push_back(p);
        cout << "\nClient added successfully." << endl;
        Pause();
    }

    void DeleteClient()
    {
        if (_clients.empty())
        {
            cout << "Nothing to delete." << endl;
            Pause();
            return;
        }

        string acName, pinCode;
        cout << "Enter account number to delete:" << endl;
        cin >> acName;
        cout << "Enter your PIN code:" << endl;
        cin >> pinCode;

        for (auto it = _clients.begin(); it != _clients.end(); ++it)
        {
            if (it->AccountNumber == acName && it->PinCode == pinCode)
            {
                _clients.erase(it);
                cout << "\nClient deleted successfully." << endl;
                Pause();
                return;
            }
        }

        cout << "Not found." << endl;
        Pause();
    }

    void UpdateClient()
    {
        if (_clients.empty())
        {
            cout << "Nothing to update." << endl;
            Pause();
            return;
        }

        string acName, pinCode;
        cout << "Enter account number to update:" << endl;
        cin >> acName;
        cout << "Enter your PIN code:" << endl;
        cin >> pinCode;

        for (auto& client : _clients)
        {
            if (client.AccountNumber == acName && client.PinCode == pinCode)
            {
                cout << "\n*********************************" << endl;
                cout << "Please enter your new Full Name:" << endl;
                cin.ignore();
                getline(cin, client.Name);
                cout << "Please enter new Account Number:" << endl;
                cin >> client.AccountNumber;
                cout << "Please enter new Phone Number:" << endl;
                cin >> client.Phone;
                cout << "Please enter new PIN code:" << endl;
                cin >> client.PinCode;
                cout << "Please enter new Balance:" << endl;
                cin >> client.Balance;

                cout << "\nClient updated successfully." << endl;
                Pause();
                return;
            }
        }

        cout << "\nNot found." << endl;
        Pause();
    }

    void Deposit()
    {
        if (_clients.empty())
        {
            cout << "No accounts exist yet." << endl;
            Pause();
            return;
        }

        string acName, pinCode;
        cout << "Enter account number to deposit to:" << endl;
        cin >> acName;
        cout << "Enter PIN code:" << endl;
        cin >> pinCode;

        for (auto& client : _clients)
        {
            if (client.AccountNumber == acName && client.PinCode == pinCode)
            {
                double depositAmount;
                cout << "\nEnter the amount to deposit:" << endl;
                cin >> depositAmount;

                client.Balance += depositAmount;
                cout << "\nAmount added successfully." << endl;
                cout << "\nThe deposited amount is: " << depositAmount << endl;
                cout << "\nYour current balance is: " << client.Balance << endl;
                Pause();
                return;
            }
        }

        cout << "Not found." << endl;
        Pause();
    }

    void Withdraw()
    {
        if (_clients.empty())
        {
            cout << "No accounts exist yet." << endl;
            Pause();
            return;
        }

        string acName, pinCode;
        cout << "Enter account number to withdraw from:" << endl;
        cin >> acName;
        cout << "Enter PIN code:" << endl;
        cin >> pinCode;

        for (auto& client : _clients)
        {
            if (client.AccountNumber == acName && client.PinCode == pinCode)
            {
                double withdrawAmount;
                cout << "\nEnter the amount to withdraw:" << endl;
                cin >> withdrawAmount;

                if (withdrawAmount <= client.Balance)
                {
                    client.Balance -= withdrawAmount;
                    cout << "\nAmount withdrawn successfully." << endl;
                    cout << "\nThe withdrawn amount is: " << withdrawAmount << endl;
                    cout << "\nYour current balance is: " << client.Balance << endl;
                }
                else
                {
                    cout << "\nNot enough balance." << endl;
                }
                Pause();
                return;
            }
        }

        cout << "Not found." << endl;
        Pause();
    }

    void ShowClients()
    {
        if (_clients.empty())
        {
            cout << "\nNothing yet." << endl;
            Pause();
            return;
        }

        int index = 1;
        for (const auto& client : _clients)
        {
            cout << "\n=============== CLIENT {" << index++ << "} ACCOUNT ===============" << endl;
            cout << "| Name          : " << left << setw(30) << client.Name << "|" << endl;
            cout << "| Account No.   : " << left << setw(30) << "*******" << "|" << endl;
            cout << "| Phone         : " << left << setw(30) << client.Phone << "|" << endl;
            cout << "| PIN Code      : " << left << setw(30) << "*******" << "|" << endl;
            cout << "| Balance       : " << left << setw(30) << "*******" << "|" << endl;
            cout << "===============================================" << endl;
        }
        Pause();
    }

    void SearchAccount()
    {
        if (_clients.empty())
        {
            cout << "No accounts exist yet." << endl;
            Pause();
            return;
        }

        string acName, pinCode;
        cout << "Enter account number to look for:" << endl;
        cin >> acName;
        cout << "Enter your PIN code:" << endl;
        cin >> pinCode;

        for (const auto& client : _clients)
        {
            if (client.AccountNumber == acName && client.PinCode == pinCode)
            {
                cout << "\n=============== WELCOME {" << client.Name << "} YOUR ACCOUNT ===============" << endl;
                cout << "| Name          : " << left << setw(30) << client.Name << "|" << endl;
                cout << "| Account No.   : " << left << setw(30) << client.AccountNumber << "|" << endl;
                cout << "| Phone         : " << left << setw(30) << client.Phone << "|" << endl;
                cout << "| PIN Code      : " << left << setw(30) << client.PinCode << "|" << endl;
                cout << "| Balance       : " << left << setw(30) << fixed << setprecision(2) << client.Balance << "|" << endl;
                cout << "===============================================" << endl;
                Pause();
                return;
            }
        }

        cout << "\nNot found." << endl;
        Pause();
    }

    void Pause()
    {
        cout << "Press enter to continue...";
        cin.ignore();
        cin.get();
    }

public:
    void Print()
    {
        while (true)
        {
            system("cls");
            int choice = ShowMainMenu();

            switch (choice)
            {
            case 1:
                system("cls");
                ShowClients();
                break;
            case 2:
                system("cls");
                AddNewClient();
                break;
            case 3:
                system("cls");
                DeleteClient();
                break;
            case 4:
                system("cls");
                UpdateClient();
                break;
            case 5:
                system("cls");
                Deposit();
                break;
            case 6:
                system("cls");
                Withdraw();
                break;
            case 7:
                system("cls");
                SearchAccount();
                break;
            case 8:
                return; // Exit
            }
        }
    }
};

int main()
{
    BankOneOldProject bank;
    bank.Print();
    return 0;
}