#include <iostream>
#include <ctime>
#include<string>
#include <limits>
using namespace std;


#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"


enum EnWinner { Player = 1, Com = 2, Draw = 3 };
enum EnChoice { Rock = 1, paper = 2, scissors = 3 };

class clsRockPaperScissors
{
private:
    string PlayerName;
    int PlayerWins = 0;
    int ComWins = 0;
    int Draws = 0;



    int ReadInt(string msg, int from, int to)
    {
        int num;

        while (true)
        {
            cout << msg;

            if (cin >> num && num >= from && num <= to)
                return num;


            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }


    int RandomNumber(int from, int to)
    {
        return rand() % (to - from + 1) + from;
    }

    EnChoice PlayerChoice()
    {
        cout << YELLOW << "\n (1)= Rock  (2)= paper  (3)= scissors\n" << RESET;
        return (EnChoice)ReadInt("Choose pleace: 1 or 2 or 3 ? ", 1, 3);
    }

    EnChoice ComputerChoice()
    {
        return (EnChoice)RandomNumber(1, 3);
    }

    EnWinner WhoWin(EnChoice player, EnChoice com)
    {
        if (player == com)
            return Draw;

        if ((player == Rock && com == scissors) ||
            (player == paper && com == Rock) ||
            (player == scissors && com == paper))
            return Player;

        return Com;
    }

    string ChoiceName(EnChoice com)
    {
        switch (com)
        {
        case Rock: return "Rock  ";
        case paper: return "paper  ";
        case scissors:  return "scissors  ";
        }
        return "";
    }

    void PrintRoundResult(EnChoice player, EnChoice com, EnWinner win)
    {
        cout << BLUE << "Player : " << RESET << ChoiceName(player) << endl;
        cout << BLUE << "Computer : " << RESET << ChoiceName(com) << endl;

        if (win == Player)
        {
            cout << GREEN << "Winner : player name >> " << PlayerName << RESET << endl;
            PlayerWins++;
        }
        else if (win == Com)
        {
            cout << RED << "Winner : Computer  " << RESET << endl;
            ComWins++;
        }
        else
        {
            cout << YELLOW << "Draw!  " << RESET << endl;
            Draws++;
        }
    }

    void FinalResult()
    {
        cout << "\n===== FINAL RESULT =====\n";
        cout << GREEN << PlayerName << " Wins: " << PlayerWins << RESET << endl;
        cout << RED << "Computer Wins: " << ComWins << RESET << endl;
        cout << YELLOW << "Draws: " << Draws << RESET << endl;

        if (PlayerWins > ComWins)
            cout << GREEN << PlayerName << "  YOU WIN THE GAME \n" << RESET;
        else if (ComWins > PlayerWins)
            cout << RED << "\n COMPUTER WINS \n" << RESET;
        else
            cout << YELLOW << "\n GAME DRAW\n" << RESET;
    }

public:
    void StartGame()
    {
        cout << "Enter Player Name pleace : ";
        cin >> PlayerName;

        char playAgain;
        do
        {
            PlayerWins = ComWins = Draws = 0;


            cout << "\nHow many rounds? ";
            int rounds = ReadInt("Enter the number of rounds from 1 to 10000 \n", 1, 10000);


            for (int i = 1; i <= rounds; i++)
            {
                cout << "\n--- Round " << i << " ---\n";
                EnChoice player = PlayerChoice();
                EnChoice com = ComputerChoice();
                EnWinner win = WhoWin(player, com);
                PrintRoundResult(player, com, win);
            }

            FinalResult();

            cout << "\nPlay again? (y/n): ";
            cin >> playAgain;

        } while (playAgain == 'y' || playAgain == 'Y');
    }
};




int main()
{

    srand(time(NULL));
    clsRockPaperScissors game;
    game.StartGame();
    return 0;
}
