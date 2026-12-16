#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus() const {

    static const int lines[8][6] = {
        {0,0,0,1,0,2},
        {1,0,1,1,1,2},
        {2,0,2,1,2,2},

        {0,0,1,0,2,0},
        {0,1,1,1,2,1},
        {0,2,1,2,2,2},

        {0,0,1,1,2,2},
        {0,2,1,1,2,0}
    };

    int total = 0;

    for (const auto& line : lines) {

        if (board[line[0]][line[1]] == 'S' &&
            board[line[2]][line[3]] == 'U' &&
            board[line[4]][line[5]] == 'S') {

            ++total;
        }
    }

    return total;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {

    const int x = move.get_x();
    const int y = move.get_y();

    const char symbol = move.get_symbol();

    if (!in_bounds(x, y) ||
        board[x][y] != BLANK ||
        (symbol != 'S' && symbol != 'U')) {

        return false;
    }

    const int old_total = count_sus();

    board[x][y] = symbol;

    const int gained = count_sus() - old_total;

    if (symbol == 'S')
        s_score += gained;
    else
        u_score += gained;

    score_history.emplace_back(symbol, gained);

    ++n_moves;

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {

    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;

    --n_moves;

    if (!score_history.empty()) {

        const auto [symbol, gained] = score_history.back();

        score_history.pop_back();

        if (symbol == 'S')
            s_score -= gained;
        else
            u_score -= gained;
    }

    return true;
}

bool SUSBoard::is_win(
    const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char opponent =
        player.get_symbol() == 'S' ? 'U' : 'S';

    return get_score(player.get_symbol()) >
           get_score(opponent);
}

bool SUSBoard::is_lose(
    const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char opponent =
        player.get_symbol() == 'S' ? 'U' : 'S';

    return get_score(player.get_symbol()) <
           get_score(opponent);
}

bool SUSBoard::is_draw(
    const bgf::Player<char>& player) const {

    (void)player;

    return n_moves == 9 && s_score == u_score;
}

std::unique_ptr<bgf::Board<char>>
SUSBoard::clone() const {

    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    if (symbol != 'S' && symbol != 'U')
        return moves;

    for (int r = 0; r < rows; ++r) {

        for (int c = 0; c < columns; ++c) {

            if (board[r][c] == BLANK) {

                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}

int SUSBoard::get_score(char symbol) const {

    if (symbol == 'S')
        return s_score;

    if (symbol == 'U')
        return u_score;

    return 0;
}

// AI Player

SUSAIPlayer::SUSAIPlayer(
    std::string name,
    char symbol)

    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>>
SUSAIPlayer::choose_move() {

    const auto* current =
        dynamic_cast<const SUSBoard*>(
            this->get_board_ptr());

    if (!current)
        return std::nullopt;

    auto moves =
        current->get_valid_moves(this->symbol);

    if (moves.empty())
        return std::nullopt;

    int best_gain = -1;

    std::optional<bgf::Move<char>> best;

    for (const auto& move : moves) {

        auto trial =
            std::make_unique<SUSBoard>(*current);

        const int before =
            trial->get_score(this->symbol);

        trial->update_board(move);

        const int gain =
            trial->get_score(this->symbol) - before;

        if (gain > best_gain) {

            best_gain = gain;
            best = move;
        }
    }

    return best;
}

// Console UI

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    auto make_player =
        [this](const std::string& label,
               char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name =
            prompt_player_name(label);
        
        auto type =
            prompt_player_type(label);

        
        if (symbol == 'S')
            std::cout << "\n";    

        if (type == bgf::PlayerType::RANDOM) {

            return std::make_shared<
                bgf::RandomPlayer<char>>(name, symbol);
        }

        if (type == bgf::PlayerType::AI) {

            return std::make_shared<
                SUSAIPlayer>(name, symbol);
        }

        return std::make_shared<
            bgf::Player<char>>(
                name,
                symbol,
                bgf::PlayerType::HUMAN);
    };

    std::cout
        << "Player 1 always places S; "
        << "Player 2 always places U.\n";

    return {
        make_player("Player 1 (S)", 'S'),
        make_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol()
        << "), enter row and column (0-2): ";

    while (!(std::cin >> row >> col) ||
           row < 0 || row > 2 ||
           col < 0 || col > 2) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        std::cout
            << "Invalid input. Enter row and column from 0 to 2: ";
    }

    return bgf::Move<char>(
        row,
        col,
        player.get_symbol());
}