#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

struct sClient
{
    string AccountName;
    string Pincode;
    string Name;
    string Phone;
    double Balance;
};

enum mainmenuop
{
    Deposit = 1,
    Withdraw = 2,
    transectione = 3,
    Exit = 4
};

string ClientToLine(sClient client)
{
    return client.AccountName + "|" +
        client.Name + "|" +
        client.Phone + "|" +
        client.Pincode + "|" +
        to_string(client.Balance);
}

sClient LineToClient(string line)
{
    sClient client;
    vector<string> parts;
    string temp = "";
    for (char c : line)
    {
        if (c == '|')
        {
            parts.push_back(temp);
            temp = "";
        }
        else
        {
            temp += c;
        }
    }
    parts.push_back(temp);
    if (parts.size() == 5)
    {
        client.AccountName = parts[0];
        client.Name = parts[1];
        client.Phone = parts[2];
        client.Pincode = parts[3];
        client.Balance = stod(parts[4]);
    }
    return client;
}

void SaveAllClientsToFile(vector<sClient>& Clients)
{
    fstream myfile("file.txt", ios::out);
    if (myfile.is_open())
    {
        for (const auto& client : Clients)
        {
            myfile << ClientToLine(client) << endl;
        }
        myfile.close();
    }
}

void SaveClientToFile(sClient& client)
{
    fstream myfile("file.txt", ios::out | ios::app);
    if (myfile.is_open())
    {
        myfile << ClientToLine(client) << endl;
        myfile.close();
    }
}

void LoadClientsFromFile(vector<sClient>& Clients)
{
    fstream myfile("file.txt", ios::in);
    if (myfile.is_open())
    {
        string line;
        while (getline(myfile, line))
        {
            Clients.push_back(LineToClient(line));
        }
        myfile.close();
    }
}

void UpdateClientInList(vector<sClient>& Clients, sClient& updatedClient)
{
    for (sClient& client : Clients)
    {
        if (client.Pincode == updatedClient.Pincode)
        {
            client = updatedClient;
            break;
        }
    }
}

bool chakeaccount(vector<sClient>& Clients, sClient& p)
{
    string Pin;
    cout << " Enter Your Pin\n";
    cin >> Pin;
    for (sClient& VV : Clients)
    {
        if (Pin == VV.Pincode)
        {
            p = VV;
            return true;
        }
    }
    return false;
}

void loginscreen(int& choice)
{
    system("cls");
    cout << "=========== Welcome to My Bank System ===========\n";
    cout << "[1] Enter Your Pin\n";
    cout << "[2] Exit\n";
    cout << "==================================================\n";
    cout << "Please choose an option: ";
    cin >> choice;
}

void ShowMainMenu(sClient& p)
{
    cout << setw(40) << "HI  {" << p.Name << "} \n" << "\t\t\t\t\t" << "Your Balance Is " << p.Balance << endl;
    cout << setw(40) << "  \n        welcome to ''ALrajhi'' ATM    \n ";
    cout << setw(40) << "\n====================================================\n";
    cout << setw(40) << "\n[ 1 ]  Deposit \n";
    cout << setw(40) << "\n[ 2 ]  Withdraw \n";
    cout << setw(40) << "\n[ 3 ] transectione   \n";
    cout << setw(40) << "\n[ 4 ]  Exit\n";
    cout << setw(40) << "\n====================================================\n";
    cout << setw(40) << "  \nChoose option\n";
}

void deposit(sClient& cc)
{
    cout << "\n\n enter the amount of depost \n";
    int deposit;
    cin >> deposit;

    cc.Balance += deposit;

    cout << "\n\n amount add secsessfuly \n\n";
    cout << "\n\n the deposit amount is   " << deposit;
    cout << "\n\n your current woth is  " << cc.Balance << endl;
}

void withdraw(sClient& p)
{
    cout << "\n\n enter the amount of depost \n";
    int Withdraw;
    cin >> Withdraw;
    if (p.Balance > Withdraw)
    {
        system("cls");
        p.Balance -= Withdraw;
        cout << "\n\n amount widthrawed secsessfuly \n\n";
        cout << "\n\n the widthraw amount is   " << Withdraw;
        cout << "\n\n your current woth is  " << p.Balance << endl;
    }
    else
    {
        system("cls");
        cout << "\n no enough mony\n";
    }
}

void transaction(vector<sClient>& Client, sClient& P)
{
    bool found = false;
    string Accountname;
    cout << "\n Enter The name of the Account to send mony to \n";
    cin >> Accountname;
    for (sClient& VV : Client)
    {
        if (Accountname == VV.AccountName)
        {
            found = true;
            if (P.AccountName == VV.AccountName)
            {
                cout << "\n you cant send mony to your self \n";
                return;
            }
            int Amount;
            cout << "\n Account Found Secssefuly \n";
            cout << "\n enter the amount of mony you are sending\n";
            cin >> Amount;
            while (Amount < 10)
            {
                cout << "\n The limit of transaction is 10 \n";
                cout << "\n try again\n";
                cin >> Amount;
            }
            if (Amount > P.Balance)
            {
                cout << "\n❌  no enough balance.\n";
                cin >> Amount;
                return;
            }
            if (Amount <= P.Balance)
            {
                VV.Balance += Amount;
                P.Balance -= Amount;
                cout << "\n Amount add secssefuly\n";
                cout << "\nyour Balance after transaction is\n";
                cout << "[" << P.Balance << "]";
            }

            return;
        }
    }
    if (!found)
    {
        cout << "\n Account not found \n";
    }
}

void Backtomain()
{
    cout << "\nPress any key to back to the main menu\n";
    system("pause");
}

void loginoptions(sClient& p, vector<sClient>& Client)
{
    while (true)
    {
        ShowMainMenu(p);
        mainmenuop E;
        int c;
        cin >> c;
        E = (mainmenuop)c;

        switch (E)
        {
        case Deposit:
            system("cls");
            deposit(p);
            Backtomain();
            system("cls");
            UpdateClientInList(Client, p);
            SaveAllClientsToFile(Client);
            break;
        case Withdraw:
            system("cls");
            withdraw(p);
            Backtomain();
            system("cls");
            UpdateClientInList(Client, p);
            SaveAllClientsToFile(Client);
            break;
        case transectione:
            system("cls");
            transaction(Client, p);
            system("cls");
            UpdateClientInList(Client, p);
            SaveAllClientsToFile(Client);
            break;
        case Exit:
            exit(0);
            break;
        default:
            system("pause");
            system("cls");
            break;
        }
    }
}

void MainMenuBeforeLogin(vector<sClient>& Clients, sClient& p)
{
    LoadClientsFromFile(Clients);
    int choice;
    while (true)
    {
        loginscreen(choice);
        if (choice == 1)
        {
            int maxtrayes = 3;
            while (!chakeaccount(Clients, p))
            {
                if (maxtrayes == 1)
                {
                    cout << "\n you are Blocked \n";
                    exit(0);
                }
                maxtrayes--;
                cout << "\n Invaaled Pin  plese try again\n";
                cout << "  [" << maxtrayes << "]   try(s)" << "Remain";
            }
            cout << "\nLoged in secssesfully\n";
            system("cls");
            loginoptions(p, Clients);
        }
        else if (choice == 2)
        {
            cout << " Thank you \n";
            exit(0);
        }
        else
        {
            system("cls");
            cout << "\nEnvalld selectione\n";
        }
    }
}

int main()
{
    vector<sClient> Clients;
    sClient p;
    MainMenuBeforeLogin(Clients, p);

    return 0;
}