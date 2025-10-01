
#include <iostream>
using namespace std;
void showBoard ()
{
        cout<<endl<<endl;
        cout<<"choose one of these options :\n";
        cout<<"1 : start the game\n";
        cout<<"2 : obtain additional information about the game\n";
        cout<<"0 : exit from the game\n";
}

void displayBoard(char A[])
{
    cout << "\n Current Board:\n";
    cout << " " << A[0] << " | " << A[1] << " | " << A[2] << "\n";
    cout << "-----------\n";
    cout << " " << A[3] << " | " << A[4] << " | " << A[5] << "\n";
    cout << "-----------\n";
    cout << " " << A[6] << " | " << A[7] << " | " << A[8] << "\n\n";
}
void placeMark (char A[], char mark)
{
    int position;
    bool validMove = false;
    
    while (!validMove)
    {
        cout << "Player " << mark << "'s turn:\n";
        cout << "Enter position (0-8): ";
        cin >> position;
        
        if (position >= 0 && position <= 8)
        {
            if (A[position] == '\0')
            {
                A[position] = mark;
                validMove = true;
            }
            else
            {
                cout << "Position already occupied! Try again.\n";
            }
        }
        else
        {
            cout << "Invalid position! Enter a number between 0-8.\n";
        }
    }
    
    displayBoard(A);
}
bool checkPlayerWin(char A[], char player)
{
    if ((A[0]==player && A[1]==player && A[2]==player) ||
        (A[3]==player && A[4]==player && A[5]==player) ||
        (A[6]==player && A[7]==player && A[8]==player))
        return true;
    
    if ((A[0]==player && A[3]==player && A[6]==player) ||
        (A[1]==player && A[4]==player && A[7]==player) ||
        (A[2]==player && A[5]==player && A[8]==player))
        return true;
    
    if ((A[0]==player && A[4]==player && A[8]==player) ||
        (A[2]==player && A[4]==player && A[6]==player))
        return true;
        
    return false;
}

void checkWin(char A[], bool &gameActive, char currentPlayer)
{
    if (checkPlayerWin(A, currentPlayer))
    {
        cout<<"Player " << currentPlayer << " won!\n"<<"CONGRATULATIONS!!\n";
        gameActive = false;
    }
}
bool checkMovesAvailable(char A[],int n)
{
    int i;
    for (i=0;i<n;i++)
    {
        if(A[i]=='\0')
        {
            return true;
        }
    }
    return false;
}

char getValidPlayerMark()
{
    char mark;
    bool validMark = false;
    
    while (!validMark)
    {
        cout<<"Enter the mark of the player who will start first (X or O): ";
        cin>>mark;
        
        if (mark == 'X' || mark == 'x' || mark == 'O' || mark == 'o')
        {
            mark = (mark == 'x') ? 'X' : mark;
            mark = (mark == 'o') ? 'O' : mark;
            validMark = true;
        }
        else
        {
            cout << "Invalid input! Please enter only 'X' or 'O'.\n";
        }
    }
    
    return mark;
}

void initializeBoard(char A[])
{
    for (int i = 0; i < 9; i++)
    {
        A[i] = '\0';
    }
}

void showGameInstructions()
{
    cout << "\nPositions are numbered 0-8 like this:\n";
    cout << " 0 | 1 | 2 \n-----------\n 3 | 4 | 5 \n-----------\n 6 | 7 | 8 \n\n";
}

void playGame()
{
    char A[9];
    char mark;
    bool gameActive = true;
    bool movesAvailable = true;
    
    cout<<"Let's start the game!\n";
    
    mark = getValidPlayerMark();
    initializeBoard(A);
    showGameInstructions();
    displayBoard(A);
    
    while (gameActive && movesAvailable)
    {
        placeMark(A, mark);
        checkWin(A, gameActive, mark);
        
        if (gameActive)
        {
            movesAvailable = checkMovesAvailable(A, 9);
            
            if (movesAvailable)
            {
                mark = (mark == 'X') ? 'O' : 'X';
            }
        }
    }
    
    if (gameActive && !movesAvailable)
    {
        cout << "It's a tie! Good game!\n";
    }
    
    cout << "\nGame Over!\n";
}

void showGameInfo()
{
    cout<<"Information about the game:\n";
    cout<<"Players take turns placing their marks (X or O) on the board.\n";
    cout<<"The goal is to get three of your marks in a row, column, or diagonal.\n";
    cout<<"Input a number from 0-8 to place your mark in that position.\n\n";
    cout<<"Board positions:\n";
    cout << " 0 | 1 | 2 \n-----------\n 3 | 4 | 5 \n-----------\n 6 | 7 | 8 \n\n";
}
int main () 
{
    int option;
    
    cout<<"Welcome to Tic-Tac-Toe Game\n\n";
    showBoard();
    cin>>option;
    
    while (option != 0)
    {
        if (option == 1)
        {
            playGame();
        }
        else if (option == 2)
        {
            showGameInfo();
        }
        else
        {
            cout<<"Invalid option! Please enter 1, 2, or 0.\n";
        }
        
        showBoard();
        cin>>option;
    }
    
    return 0;
}