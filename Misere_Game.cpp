#include "Misere_Game.h"
#include <cstdlib>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>

// Shared input helpers: Human, Random Computer, and Smart AI.
namespace
{
    std::shared_ptr<bgf::Player<char>> create_player(
        const std::string &name, char symbol)
    {

        std::cout << "Choose player " << symbol << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n"
                  << "3. Smart AI\n> ";

        int choice;
        while (!(std::cin >> choice) || choice < 1 || choice > 3)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        if (choice == 2)
        {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (choice == 3)
        {
            return std::make_shared<MisereSmartPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    }

    bgf::Move<char> read_move(const bgf::Player<char> &player, int max_index)
    {
        int x, y;

        std::cout << "\n"
                  << player.get_name() << " (" << player.get_symbol()
                  << "), enter x and y (0 to " << max_index << "): ";

        while (!(std::cin >> x >> y) ||
               x < 0 || x > max_index || y < 0 || y > max_index)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again: ";
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}

// ==================== MisereBoard ====================
MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

bool MisereBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK ||
        (sym != 'X' && sym != 'O'))
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char> &) const
{
    // GameEngine declares the opponent the winner when is_lose is true.
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    // Three matching symbols in any row or column cause a loss.
    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))
        {
            return true;
        }
    }

    // Check the two diagonals.
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves != 9)
        return false;

    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> opponent("Opponent", other, bgf::PlayerType::HUMAN);
    return !is_lose(player) && !is_lose(opponent);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O')
        return moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== MisereSmartPlayer ====================

namespace
{
    bool misere_line_exists(const std::vector<std::vector<char>> &cells,
                            char symbol)
    {
        for (int i = 0; i < 3; ++i)
        {
            if ((cells[i][0] == symbol && cells[i][1] == symbol && cells[i][2] == symbol) ||
                (cells[0][i] == symbol && cells[1][i] == symbol && cells[2][i] == symbol))
            {
                return true;
            }
        }
        return (cells[0][0] == symbol && cells[1][1] == symbol && cells[2][2] == symbol) ||
               (cells[0][2] == symbol && cells[1][1] == symbol && cells[2][0] == symbol);
    }

    int misere_minimax(std::vector<std::vector<char>> &cells, char turn,
                       char ai_symbol, int depth)
    {
        if (misere_line_exists(cells, turn))
        {
            return (turn == ai_symbol) ? -10 + depth : 10 - depth;
        }

        bool has_empty = false;
        for (const auto &row : cells)
            for (char cell : row)
                if (cell == ' ')
                    has_empty = true;
        if (!has_empty)
            return 0;

        char other = (turn == 'X') ? 'O' : 'X';
        bool maximizing = (turn == ai_symbol);
        int best = maximizing ? std::numeric_limits<int>::min()
                              : std::numeric_limits<int>::max();

        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                if (cells[i][j] != ' ')
                    continue;
                cells[i][j] = turn;
                int score = misere_minimax(cells, other, ai_symbol, depth + 1);
                cells[i][j] = ' ';
                if (maximizing)
                    best = std::max(best, score);
                else
                    best = std::min(best, score);
            }
        }
        return best;
    }
}

MisereSmartPlayer::MisereSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

std::optional<bgf::Move<char>> MisereSmartPlayer::choose_move()
{
    const auto *misere = dynamic_cast<const MisereBoard *>(this->get_board_ptr());
    if (!misere)
        return std::nullopt;

    auto cells = misere->get_board_matrix();
    auto moves = misere->get_valid_moves(this->symbol);
    if (moves.empty())
        return std::nullopt;

    char opponent = (this->symbol == 'X') ? 'O' : 'X';
    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;

    for (const auto &move : moves)
    {
        cells[move.get_x()][move.get_y()] = this->symbol;
        int score = misere_minimax(cells, opponent, this->symbol, 1);
        cells[move.get_x()][move.get_y()] = ' ';

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players()
{
    return {
        create_player(prompt_player_name("Player X"), 'X'),
        create_player(prompt_player_name("Player O"), 'O')};
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(
    const bgf::Player<char> &player)
{
    return read_move(player, 2);
}

void play_misere()
{
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
