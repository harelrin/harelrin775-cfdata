// CF: 3C 2026-12-20T06:09:04Z COMPILATION_ERROR 0ms 0KiB
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

char board[3][3];

int main()
{
    int cross = 0, nought = 0;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cin >> board[i][j];
            if (board[i][j] == 'X')
                cross++;
            if (board[i][j] == '0')
                nought++;
        }
    }

    // illegal
    if (abs(cross - nought) > 1 || nought > cross)
    {
        cout << "illegal" << endl;
        return 0;
    }

    // check rows
    bool first_won = false;
    bool second_won = false;
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
        {
            if (board[i][0] == 'X')
            {
                first_won = true;
            }
            else if (board[i][0] == '0')
            {
                second_won = true;
            }
        }
    }

    // check columns
    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
        {
            if (board[0][i] == 'X')
            {
                first_won = true;
            }
            else if (board[0][i] == '0')
            {
                second_won = true;
            }
        }
    }

    // check diag
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
    {
        if (board[0][0] == 'X')
        {
            first_won = true;
        }
        else if (board[0][0] == '0')
        {
            second_won = true;
        }
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
    {
        if (board[0][2] == 'X')
        {
            first_won = true;
        }
        else if (board[0][2] == '0')
        {
            second_won = true;
        }
    }

    if (first_won && second_won)
    {
        cout << "illegal";
        return 0;
    }

    if (second_won && cross > nought || first_won && cross == naught)
    {
        cout << "illegal";
        return 0;
    }

    if (first_won)
    {
        cout << "the first player won";
        return 0;
    }
    else if (second_won)
    {
        cout << "the second player won";
        return 0;
    }

    // draw
    if (cross + nought == 9)
    {
        cout << "draw";
        return 0;
    }

    // left
    // cout << cross << ' ' << nought << endl;
    if (cross == nought)
    {
        cout << "first";
        return 0;
    }
    else
    {
        cout << "second";
        return 0;
    }
}