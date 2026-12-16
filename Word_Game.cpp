#include "Word_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
    load_dictionary();
}

void WordBoard::load_dictionary()
{
    ifstream file("dic.txt");
    string word;

    while (file >> word)
    {
        if (word.size() != 3)
            continue;

        for (char& letter : word)
            letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));

        dictionary.insert(word);
    }

    if (!file.is_open())
        cout << "Warning: dic.txt was not found. Put it beside the exe.\\n";
}

bool WordBoard::is_valid_word(const string& word) const
{
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(
        toupper(static_cast<unsigned char>(move.get_symbol())));

    if (n_moves >= 9 || !in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    if (letter < 'A' || letter > 'Z')
        return false;

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const
{
    return make_unique<WordBoard>(*this);
}

bool WordBoard::is_win(const bgf::Player<char>& player) const
{
    // Check rows.
    for (int i = 0; i < 3; i++)
    {
        string word;
        for (int j = 0; j < 3; j++)
            word += board[i][j];

        if (word.find(BLANK) == string::npos && is_valid_word(word))
            return true;
    }

    // Check columns.
    for (int j = 0; j < 3; j++)
    {
        string word;
        for (int i = 0; i < 3; i++)
            word += board[i][j];

        if (word.find(BLANK) == string::npos && is_valid_word(word))
            return true;
    }

    // Check diagonals.
    string firstDiagonal, secondDiagonal;

    for (int i = 0; i < 3; i++)
    {
        firstDiagonal += board[i][i];
        secondDiagonal += board[i][2 - i];
    }

    if (firstDiagonal.find(BLANK) == string::npos &&
        is_valid_word(firstDiagonal))
        return true;

    if (secondDiagonal.find(BLANK) == string::npos &&
        is_valid_word(secondDiagonal))
        return true;

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    if (n_moves >= 9)
        return moves;

    // Each empty square can receive any letter from A to Z.
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == BLANK)
            {
                for (char letter = 'A'; letter <= 'Z'; letter++)
                    moves.emplace_back(i, j, letter);
            }
        }
    }

    return moves;
}

// Count dictionary words that are still possible on each line.
int WordBoard::count_possible_words() const
{
    int total = 0;
    vector<string> lines;

    for (int i = 0; i < 3; i++)
    {
        string row, column;
        for (int j = 0; j < 3; j++)
        {
            row += board[i][j];
            column += board[j][i];
        }
        lines.push_back(row);
        lines.push_back(column);
    }

    string diagonal1, diagonal2;
    for (int i = 0; i < 3; i++)
    {
        diagonal1 += board[i][i];
        diagonal2 += board[i][2 - i];
    }
    lines.push_back(diagonal1);
    lines.push_back(diagonal2);

    for (const string& line : lines)
    {
        int filled = 0;
        for (char letter : line)
            if (letter != BLANK)
                filled++;

        if (filled == 0)
            continue;

        for (const string& word : dictionary)
        {
            bool matches = true;

            for (int i = 0; i < 3; i++)
            {
                if (line[i] != BLANK && line[i] != word[i])
                {
                    matches = false;
                    break;
                }
            }

            if (matches)
                total += filled * filled;
        }
    }

    return total;
}

int WordBoard::evaluate_position() const
{
    return count_possible_words();
}

// ---------------- Smart AI ----------------

WordSmartPlayer::WordSmartPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

optional<bgf::Move<char>> WordSmartPlayer::choose_move()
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

    for (const auto& move : candidates)
    {
        simulation->update_board(move);

        // Take a move immediately if it creates a valid word.
        if (simulation->is_win(selfProbe))
        {
            simulation->undo_move(move);
            return move;
        }

        auto* wordBoard = dynamic_cast<WordBoard*>(simulation.get());
        int score = wordBoard ? wordBoard->evaluate_position() : 0;

        // Check whether the opponent can win on the very next turn.
        int opponentWinningMoves = 0;
        auto replies = simulation->get_valid_moves(opponent);

        for (const auto& reply : replies)
        {
            simulation->update_board(reply);

            if (simulation->is_win(opponentProbe))
                opponentWinningMoves++;

            simulation->undo_move(reply);

            if (opponentWinningMoves > 0)
                break;
        }

        // Avoid moves that allow an immediate opponent win.
        if (opponentWinningMoves > 0)
            score -= 100000;

        simulation->undo_move(move);

        if (score > bestScore)
        {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

// ---------------- Console UI ----------------

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(2)
{
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players()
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
            players[i] = make_shared<WordSmartPlayer>(name, symbol);
        else
            players[i] = make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
    }

    return players;
}

optional<bgf::Move<char>>
WordConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, column;
    char letter;

    cout << player.get_name()
         << ", enter row, column and letter (example: 1 2 A): ";

    if (!(cin >> row >> column >> letter))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
        return nullopt;
    }

    letter = static_cast<char>(
        toupper(static_cast<unsigned char>(letter)));

    if (row < 0 || row > 2 || column < 0 || column > 2 ||
        letter < 'A' || letter > 'Z')
        return nullopt;

    return bgf::Move<char>(row, column, letter);
}
