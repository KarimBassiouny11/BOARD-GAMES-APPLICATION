#include "MemoryBoard.h"
#include <iostream>

using namespace std;

MemoryBoard::MemoryBoard(int r, int c, char B)
    : bgf::Board<char>(r, c, B)
{
}

bool MemoryBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (in_bounds(x, y))
    {
        if (get_cell(x, y) == ' ')
        {
            char symbol = move.get_symbol();
            board[x][y] = symbol;
            n_moves++;
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool MemoryBoard::is_win(const bgf::Player<char> &player) const
{
    if ((board[0][0] == board[0][1] && board[0][1] == board[0][2]))
    {
        if (board[0][1] == player.get_symbol() && board[0][1] != ' ')
        {
            x1 = 0;
            y1 = 0;
            x2 = 0;
            y2 = 1;
            x3 = 0;
            y3 = 2;
            hasWinner = true;
            return true;
        }
    }
    if ((board[1][0] == board[1][1] && board[1][1] == board[1][2]))
    {
        if (board[1][1] == player.get_symbol() && board[1][1] != ' ')
        {
            x1 = 1;
            y1 = 0;
            x2 = 1;
            y2 = 1;
            x3 = 1;
            y3 = 2;
            hasWinner = true;
            return true;
        }
    }
    if ((board[2][0] == board[2][1] && board[2][1] == board[2][2]))
    {
        if (board[2][1] == player.get_symbol() && board[2][1] != ' ')
        {
            x1 = 2;
            y1 = 0;
            x2 = 2;
            y2 = 1;
            x3 = 2;
            y3 = 2;
            hasWinner = true;
            return true;
        }
    }

    if ((board[0][0] == board[1][0] && board[1][0] == board[2][0]))
    {
        if (board[1][0] == player.get_symbol() && board[1][0] != ' ')
        {
            x1 = 0;
            y1 = 0;
            x2 = 1;
            y2 = 0;
            x3 = 2;
            y3 = 0;
            hasWinner = true;
            return true;
        }
    }
    if ((board[0][1] == board[1][1] && board[1][1] == board[2][1]))
    {
        if (board[1][1] == player.get_symbol() && board[1][1] != ' ')
        {
            x1 = 0;
            y1 = 1;
            x2 = 1;
            y2 = 1;
            x3 = 2;
            y3 = 1;
            hasWinner = true;
            return true;
        }
    }
    if ((board[0][2] == board[1][2] && board[1][2] == board[2][2]))
    {
        if (board[1][2] == player.get_symbol() && board[1][2] != ' ')
        {
            x1 = 0;
            y1 = 2;
            x2 = 1;
            y2 = 2;
            x3 = 2;
            y3 = 2;
            hasWinner = true;
            return true;
        }
    }

    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2]))
    {
        if (board[1][1] == player.get_symbol() && board[1][1] != ' ')
        {
            x1 = 0;
            y1 = 0;
            x2 = 1;
            y2 = 1;
            x3 = 2;
            y3 = 2;
            hasWinner = true;
            return true;
        }
    }
    if ((board[0][2] == board[1][1] && board[1][1] == board[2][0]))
    {
        if (board[1][1] == player.get_symbol() && board[1][1] != ' ')
        {
            x1 = 0;
            y1 = 2;
            x2 = 1;
            y2 = 1;
            x3 = 2;
            y3 = 0;
            hasWinner = true;
            return true;
        }
    }
    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char> &player) const
{
    if (is_win(player) == false)
    {
        if (n_moves == 9)
        {
            return true;
        }
    }
    return false;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const
{
    vector<vector<char>> displayBoard = board;
    for (int i = 0; i < displayBoard.size(); i++)
    {
        for (int j = 0; j < displayBoard[i].size(); j++)
        {
            if (displayBoard[i][j] == 'X' || displayBoard[i][j] == 'O')
            {
                displayBoard[i][j] = '?';
            }
        }
    }
    if (hasWinner)
    {
        displayBoard[x1][y1] = board[x1][y1];
        displayBoard[x2][y2] = board[x2][y2];
        displayBoard[x3][y3] = board[x3][y3];
    }

    return displayBoard;
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < board.size(); i++)
    {
        for (int j = 0; j < board[i].size(); j++)
        {
            if (board[i][j] == ' ')
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}