#include "FiveByFive_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK)
{
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (n_moves >= 24 || !in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const
{
    return make_unique<FiveByFiveBoard>(*this);
}

// Count each group of 3 consecutive marks. Overlapping groups count separately.
int FiveByFiveBoard::count_sequences(char symbol) const
{
    int count = 0;
    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int x = 0; x < 5; x++)
    {
        for (int y = 0; y < 5; y++)
        {
            for (int d = 0; d < 4; d++)
            {
                int x2 = x + 2 * dx[d];
                int y2 = y + 2 * dy[d];

                if (in_bounds(x2, y2) &&
                    board[x][y] == symbol &&
                    board[x + dx[d]][y + dy[d]] == symbol &&
                    board[x2][y2] == symbol)
                {
                    count++;
                }
            }
        }
    }

    return count;
}

// Evaluate possible groups of 3, not only completed groups.
int FiveByFiveBoard::evaluate_position(char symbol) const
{
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int score = 0;

    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int x = 0; x < 5; x++)
    {
        for (int y = 0; y < 5; y++)
        {
            for (int d = 0; d < 4; d++)
            {
                int x2 = x + 2 * dx[d];
                int y2 = y + 2 * dy[d];

                if (!in_bounds(x2, y2))
                    continue;

                char cells[3] = {
                    board[x][y],
                    board[x + dx[d]][y + dy[d]],
                    board[x2][y2]
                };

                int mine = 0;
                int theirs = 0;

                for (char cell : cells)
                {
                    if (cell == symbol) mine++;
                    if (cell == opponent) theirs++;
                }

                // A line containing both players cannot become a 3-in-a-row.
                if (mine > 0 && theirs > 0)
                    continue;

                if (mine == 1) score += 1;
                if (mine == 2) score += 8;
                if (mine == 3) score += 100;

                if (theirs == 1) score -= 1;
                if (theirs == 2) score -= 8;
                if (theirs == 3) score -= 100;
            }
        }
    }

    return score;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char current = player.get_symbol();
    char opponent = (current == 'X') ? 'O' : 'X';

    return count_sequences(current) > count_sequences(opponent);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char current = player.get_symbol();
    char opponent = (current == 'X') ? 'O' : 'X';

    return count_sequences(current) < count_sequences(opponent);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const
{
    if (n_moves != 24)
        return false;

    char current = player.get_symbol();
    char opponent = (current == 'X') ? 'O' : 'X';

    return count_sequences(current) == count_sequences(opponent);
}

vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    if (n_moves >= 24)
        return moves;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

// ---------------- Smart AI ----------------

FiveByFiveSmartPlayer::FiveByFiveSmartPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

optional<bgf::Move<char>> FiveByFiveSmartPlayer::choose_move()
{
    const bgf::Board<char>* currentBoard = get_board_ptr();
    if (!currentBoard)
        return nullopt;

    unique_ptr<bgf::Board<char>> simulation = currentBoard->clone();
    if (!simulation)
        return nullopt;

    auto candidates = simulation->get_valid_moves(symbol);
    if (candidates.empty())
        return nullopt;

    char opponent = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> selfProbe(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponentProbe("Opponent", opponent, bgf::PlayerType::HUMAN);

    int bestScore = numeric_limits<int>::min();
    optional<bgf::Move<char>> bestMove;

    // Try each move, then check the opponent's best reply.
    for (const auto& move : candidates)
    {
        simulation->update_board(move);

        if (simulation->is_win(selfProbe))
        {
            simulation->undo_move(move);
            return move;
        }

        int worstReply = numeric_limits<int>::max();
        auto replies = simulation->get_valid_moves(opponent);

        if (replies.empty())
        {
            auto* fiveBoard = dynamic_cast<FiveByFiveBoard*>(simulation.get());
            worstReply = fiveBoard ? fiveBoard->evaluate_position(symbol) : 0;
        }
        else
        {
            for (const auto& reply : replies)
            {
                simulation->update_board(reply);

                int replyScore;
                if (simulation->is_win(opponentProbe) ||
                    simulation->is_lose(selfProbe))
                {
                    replyScore = -10000;
                }
                else
                {
                    auto* fiveBoard = dynamic_cast<FiveByFiveBoard*>(simulation.get());
                    replyScore = fiveBoard ? fiveBoard->evaluate_position(symbol) : 0;
                }

                worstReply = min(worstReply, replyScore);
                simulation->undo_move(reply);
            }
        }

        simulation->undo_move(move);

        if (worstReply > bestScore)
        {
            bestScore = worstReply;
            bestMove = move;
        }
    }

    return bestMove;
}

// ---------------- Console UI ----------------

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(2)
{
}

array<shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++)
    {
        string label = (i == 0) ? "Player X" : "Player O";
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::RANDOM)
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        else if (type == bgf::PlayerType::AI)
            players[i] = make_shared<FiveByFiveSmartPlayer>(name, symbol);
        else
            players[i] = make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
    }

    return players;
}

optional<bgf::Move<char>>
FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, column;

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0-4): ";

    if (!(cin >> row >> column))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
        return nullopt;
    }

    if (row < 0 || row > 4 || column < 0 || column > 4)
        return nullopt;

    return bgf::Move<char>(row, column, player.get_symbol());
}
