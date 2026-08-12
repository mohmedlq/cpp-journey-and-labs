#include <iostream>
#include <ctime>
#include <cstdlib>
#include <windows.h>
#include <string>

using namespace std;

int Rounds()
{
    int number;
    do
    {
        cout << "How many rounds do you want?" << endl;
        cin >> number;
    } while (number < 0);
    return number;
}

int readRand(int from, int to)
{
    int random = rand() % (to - from + 1) + from;
    return random;
}

int player()
{
    int choice;
    cout << "\nYour choice: [1] Stone, [2] Paper, [3] Scissors\n";
    cin >> choice;

    if (choice == 1)
    {
        cout << "Player choice: Stone" << endl;
    }
    if (choice == 2)
    {
        cout << "Player choice: Paper" << endl;
    }
    if (choice == 3)
    {
        cout << "Player choice: Scissors" << endl;
    }

    return choice;
}

int computer()
{
    int cChoice = readRand(1, 3);

    if (cChoice == 1)
    {
        cout << "Computer choice: Stone" << endl;
    }
    if (cChoice == 2)
    {
        cout << "Computer choice: Paper" << endl;
    }
    if (cChoice == 3)
    {
        cout << "Computer choice: Scissors" << endl;
    }
    return cChoice;
}

void compareChoices(int playerChoice, int computerChoice, int& playert, int& tie, int& computerCount)
{
    if (playerChoice == computerChoice)
    {
        tie++;
        system("color 6F");
        cout << "[ No winner ]" << endl;
    }
    else if ((playerChoice == 1 && computerChoice == 3) ||
        (playerChoice == 2 && computerChoice == 1) ||
        (playerChoice == 3 && computerChoice == 2))
    {
        playert++;
        system("color 1F");
        cout << "[ Player won ]" << endl;
    }
    else
    {
        computerCount++;
        system("color 4F");
        cout << "[ Computer won ]" << endl;
    }
}

int print()
{
    int round = Rounds();
    int playert = 0;
    int tie = 0;
    int computerCount = 0;

    for (int i = 1; i <= round; i++)
    {
        cout << "========= ROUND [" << i << "] ========= Begin" << endl;
        int playerc = player();
        int compr = computer();
        compareChoices(playerc, compr, playert, tie, computerCount);
    }

    cout << "-------------------------------------------------------------------" << endl;
    cout << "                     +++++Game Over++++                            " << endl;
    cout << "-------------------------------------------------------------------" << endl;

    cout << "-------------------------[Game Result]-----------------------------" << endl;
    cout << "\n---------------------------------------------------\n";
    cout << " DRAW [" << tie << "] " << endl;
    cout << " PLAYER WIN [" << playert << "] " << endl;
    cout << " COMPUTER WIN [" << computerCount << "] " << endl;

    return 0;
}

int main()
{
    srand((unsigned)time(NULL));

    char pg;

    do
    {
        system("cls");
        print();
        cout << "\n---------------------------------\n";
        cout << "Play again? (y/n): ";
        cin >> pg;
    } while (pg == 'y' || pg == 'Y');

    cout << "\nGoodbye!\n";
    return 0;
}