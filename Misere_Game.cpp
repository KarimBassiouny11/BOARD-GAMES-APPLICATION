#include "Misere_Game.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

// Shared input helpers: only Human and Random Computer.
namespace {
    std::shared_ptr<bgf::Player<char>> create_player(
        const std::string& name, char symbol) {

        int choice;
        std::cout << "Choose player " << symbol << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n> ";

        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    }

    bgf::Move<char> read_move(const bgf::Player<char>& player, int max_index) {
        int x, y;

        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter x and y (0 to " << max_index << "): ";

        while (!(std::cin >> x >> y) ||
               x < 0 || x > max_index || y < 0 || y > max_index) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again: ";
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}

// ==================== MisereBoard ====================
MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK ||
        (sym != 'X' && sym != 'O')) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>&) const {
    // GameEngine declares the opponent the winner when is_lose is true.
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Three matching symbols in any row or column cause a loss.
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    // Check the two diagonals.
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;

    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> opponent("Opponent", other, bgf::PlayerType::HUMAN);
    return !is_lose(player) && !is_lose(opponent);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') return moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    return {
        create_player(prompt_player_name("Player X"), 'X'),
        create_player(prompt_player_name("Player O"), 'O')
    };
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    return read_move(player, 2);
}


void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
