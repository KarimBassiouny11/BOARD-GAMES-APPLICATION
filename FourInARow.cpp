#include "FourInARow.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {}

// Find the lowest empty row in a column

int FourInARowBoard::find_drop_row(
    int column) const {

    if (column < 0 || column >= columns)
        return -1;

    for (int row = rows - 1; row >= 0; --row) {

        if (board[row][column] == BLANK)
            return row;
    }

    return -1;
}

// Insert a piece into the selected column

bool FourInARowBoard::update_board(
    const bgf::Move<char>& move) {

    const int column = move.get_y();

    const char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    const int row = find_drop_row(column);

    if (row == -1)
        return false;

    board[row][column] = symbol;

    ++n_moves;

    return true;
}

// Undo a move

bool FourInARowBoard::undo_move(
    const bgf::Move<char>& move) {

    const int column = move.get_y();

    if (column < 0 || column >= columns)
        return false;

    for (int row = 0; row < rows; ++row) {

        if (board[row][column] != BLANK) {

            board[row][column] = BLANK;

            --n_moves;

            return true;
        }
    }

    return false;
}

// Check four connected pieces

bool FourInARowBoard::has_four(
    char symbol) const {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int r = 0; r < rows; ++r) {

        for (int c = 0; c < columns; ++c) {

            if (board[r][c] != symbol)
                continue;

            for (const auto& d : directions) {

                int end_r = r + 3 * d[0];

                int end_c = c + 3 * d[1];

                if (end_r < 0 || end_r >= rows ||
                    end_c < 0 || end_c >= columns)
                    continue;

                bool match = true;

                for (int k = 1; k < 4; ++k) {

                    if (board[r + k * d[0]]
                             [c + k * d[1]] != symbol) {

                        match = false;
                        break;
                    }
                }

                if (match)
                    return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_win(
    const bgf::Player<char>& player) const {

    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(
    const bgf::Player<char>& player) const {

    (void)player;

    return n_moves == rows * columns;
}

std::unique_ptr<bgf::Board<char>>
FourInARowBoard::clone() const {

    return std::make_unique<
        FourInARowBoard>(*this);
}

// Return all columns that are not full

std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(
    char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int c = 0; c < columns; ++c) {

        if (find_drop_row(c) != -1) {

            moves.emplace_back(0, c, symbol);
        }
    }

    return moves;
}

// AI Player

FourInARowAIPlayer::FourInARowAIPlayer(
    std::string name,
    char symbol)

    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>>
FourInARowAIPlayer::choose_move() {

    const auto* board =
        dynamic_cast<const FourInARowBoard*>(
            this->get_board_ptr());

    if (!board)
        return std::nullopt;

    auto moves =
        board->get_valid_moves(this->symbol);

    if (moves.empty())
        return std::nullopt;

    const char opponent =
        this->symbol == 'X' ? 'O' : 'X';

    // First: take an immediate winning move

    for (const auto& move : moves) {

        auto trial =
            std::make_unique<FourInARowBoard>(*board);

        trial->update_board(move);

        bgf::Player<char> probe(
            "AI",
            this->symbol,
            bgf::PlayerType::AI);

        if (trial->is_win(probe))
            return move;
    }

    // Second: block opponent's immediate win

    for (const auto& move : moves) {

        auto trial =
            std::make_unique<FourInARowBoard>(*board);

        trial->update_board(
            bgf::Move<char>(
                0,
                move.get_y(),
                opponent));

        bgf::Player<char> probe(
            "Opponent",
            opponent,
            bgf::PlayerType::AI);

        if (trial->is_win(probe))
            return move;
    }

    // Otherwise: prefer the center column

    return *std::min_element(
        moves.begin(),
        moves.end(),
        [](const auto& a, const auto& b) {

            return std::abs(a.get_y() - 3) <
                   std::abs(b.get_y() - 3);
        });
}

// Console UI

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(2) {}


void FourInARowConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    if (matrix.empty() || matrix[0].empty())
        return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";

    for (int j = 0; j < cols; ++j)
        std::cout << "  " << j << " ";

    std::cout << "\n   " << std::string(29, '-') << "\n";

    for (int i = 0; i < rows; ++i) {

        std::cout << " " << i << " |";

        for (int j = 0; j < cols; ++j)
            std::cout << " " << matrix[i][j] << " |";

        std::cout << "\n   " << std::string(29, '-') << "\n";
    }

    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {

    auto make_player =
        [this](const std::string& label,
               char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name =
            prompt_player_name(label);

        auto type =
            prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {

            return std::make_shared<
                bgf::RandomPlayer<char>>(name, symbol);
        }

        if (type == bgf::PlayerType::AI) {

            return std::make_shared<
                FourInARowAIPlayer>(name, symbol);
        }

        return std::make_shared<
            bgf::Player<char>>(
                name,
                symbol,
                bgf::PlayerType::HUMAN);
    };

    return {
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int column;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol()
        << "), choose column (0-6): ";

    while (!(std::cin >> column) ||
           column < 0 || column > 6) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        std::cout
            << "Invalid column. Enter a number from 0 to 6: ";
    }

    return bgf::Move<char>(
        0,
        column,
        player.get_symbol());
}