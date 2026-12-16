#include "Diamond_Game.h"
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

// ==================== DiamondBoard ====================
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLANK) {

    // 25 playable cells, like the diamond shown in the assignment.
    // The other 24 cells are outside the diamond.
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (std::abs(i - 3) + std::abs(j - 3) > 3) {
                board[i][j] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // A blocked cell is not BLANK, so it is rejected too.
    if (!in_bounds(x, y) || board[x][y] != BLANK ||
        (sym != 'X' && sym != 'O')) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Horizontal, vertical, main diagonal, secondary diagonal.
    int dx[4] = {0, 1, 1, 1};
    int dy[4] = {1, 0, 1, -1};

    bool has_three[4] = {false, false, false, false};
    bool has_four[4] = {false, false, false, false};

    // For each direction, count consecutive matching symbols.
    // Start at each cell so that all possible lines are checked.
    for (int dir = 0; dir < 4; ++dir) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                int x = i;
                int y = j;
                int count = 0;

                while (in_bounds(x, y) && board[x][y] == s) {
                    ++count;
                    x += dx[dir];
                    y += dy[dir];
                }

                if (count >= 3) has_three[dir] = true;
                if (count >= 4) has_four[dir] = true;
            }
        }
    }

    // One direction must contain 3 and a different direction must contain 4.
    for (int a = 0; a < 4; ++a) {
        for (int b = 0; b < 4; ++b) {
            if (a != b && has_three[a] && has_four[b]) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != 25) return false;

    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> opponent("Opponent", other, bgf::PlayerType::HUMAN);
    return !is_win(player) && !is_win(opponent);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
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

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    return {
        create_player(prompt_player_name("Player X"), 'X'),
        create_player(prompt_player_name("Player O"), 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    return read_move(player, 6);
}

void DiamondConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    // Keep the original row and column indices and hide blocked cells.
    std::cout << "\n  ";
    for (int j = 0; j < 7; ++j) {
        std::cout << std::setw(4) << j;
    }
    std::cout << "\n";

    for (int i = 0; i < 7; ++i) {
        std::cout << std::setw(2) << i << "  ";
        for (int j = 0; j < 7; ++j) {
            if (matrix[i][j] == '#') {
                std::cout << "    ";
            }
            else {
                std::cout << "[" << matrix[i][j] << "] ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}


void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
