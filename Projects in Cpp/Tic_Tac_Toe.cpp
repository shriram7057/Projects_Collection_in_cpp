/*
README:
# Tic Tac Toe Game
A modern console-based Tic Tac Toe game for two players.
## Features
- Player turn tracking
- Win and draw detection
*/

#include <iostream>
using namespace std;

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};

void drawBoard()
{
    cout << "\n";
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            cout << board[i][j] << " ";
        cout << endl;
    }
}

bool checkWin()
{
    for (int i = 0; i < 3; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return true;
    for (int j = 0; j < 3; j++)
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return true;
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return true;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return true;
    return false;
}

int main()
{
    int choice, turn = 0;
    char mark;
    do
    {
        drawBoard();
        mark = (turn % 2 == 0) ? 'X' : 'O';
        cout << "\nPlayer " << (turn % 2 + 1) << " (" << mark << "), choose a cell: ";
        cin >> choice;
        int r = (choice - 1) / 3, c = (choice - 1) % 3;
        if (board[r][c] == 'X' || board[r][c] == 'O')
        {
            cout << "Cell already taken!\n";
            continue;
        }
        board[r][c] = mark;
        turn++;
        if (checkWin())
        {
            drawBoard();
            cout << "\nPlayer " << (turn % 2 == 0 ? 2 : 1) << " Wins!\n";
            break;
        }
    } while (turn < 9);
    if (!checkWin())
        cout << "\nIt's a Draw!\n";
}
