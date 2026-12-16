#include "FourByFour_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

// ==================== FourByFourBoard ====================

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, ' ')
{
    // Starting positions shown in the assignment figure.
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int toX = move.get_x();
    int toY = move.get_y();

    auto origin = move.get_origin();
    int fromX = origin->first;
    int fromY = origin->second;

    char symbol = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY))
        return false;

    if (board[fromX][fromY] != symbol || board[toX][toY] != ' ')
        return false;

    // A token can move one square horizontally or vertically only.
    if (std::abs(fromX - toX) + std::abs(fromY - toY) != 1)
        return false;

    board[toX][toY] = symbol;
    board[fromX][fromY] = ' ';
    ++n_moves;

    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int toX = move.get_x();
    int toY = move.get_y();

    auto origin = move.get_origin();
    int fromX = origin->first;
    int fromY = origin->second;
    char symbol = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY))
        return false;

    // The destination must contain the moved token and its old cell must be empty.
    if (board[toX][toY] != symbol || board[fromX][fromY] != ' ')
        return false;

    board[fromX][fromY] = symbol;
    board[toX][toY] = ' ';
    if (n_moves > 0)
        --n_moves;

    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    // Check every group of three consecutive cells horizontally,
    // vertically, and diagonally.
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (j + 2 < 4 &&
                board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol)
                return true;

            if (i + 2 < 4 &&
                board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
                return true;

            if (i + 2 < 4 && j + 2 < 4 &&
                board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol)
                return true;

            if (i + 2 < 4 && j - 2 >= 0 &&
                board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>&) const
{
    // Extra rule: end the game after 50 accepted moves to avoid endless play.
    return n_moves >= 50;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const
{
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int fromX = 0; fromX < 4; ++fromX)
    {
        for (int fromY = 0; fromY < 4; ++fromY)
        {
            if (board[fromX][fromY] != symbol)
                continue;

            // Four possible directions: up, down, left, right.
            const int dx[] = {-1, 1, 0, 0};
            const int dy[] = {0, 0, -1, 1};

            for (int k = 0; k < 4; ++k)
            {
                int toX = fromX + dx[k];
                int toY = fromY + dy[k];

                if (in_bounds(toX, toY) && board[toX][toY] == ' ')
                    moves.emplace_back(toX, toY, symbol, fromX, fromY);
            }
        }
    }

    return moves;
}

// ==================== FourByFourSmartPlayer ====================

FourByFourSmartPlayer::FourByFourSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char FourByFourSmartPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

// Positive scores favor this AI; negative scores favor its opponent.
int FourByFourSmartPlayer::evaluate_board(const bgf::Board<char>& current) const
{
    const char opponent = opponent_symbol();
    int score = 0;

    auto cells = current.get_board_matrix();

    auto score_line = [&](int x1, int y1, int x2, int y2, int x3, int y3)
    {
        int mine = 0;
        int theirs = 0;

        char line[3] = {
            cells[x1][y1],
            cells[x2][y2],
            cells[x3][y3]
        };

        for (char cell : line)
        {
            if (cell == symbol) ++mine;
            else if (cell == opponent) ++theirs;
        }

        // A line containing both symbols cannot become a winning line.
        if (mine > 0 && theirs > 0)
            return;

        if (mine == 1) score += 2;
        else if (mine == 2) score += 15;
        else if (mine == 3) score += 1000;

        if (theirs == 1) score -= 2;
        else if (theirs == 2) score -= 18;
        else if (theirs == 3) score -= 1000;
    };

    // All three-cell windows in rows, columns, and both diagonal directions.
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (j + 2 < 4)
                score_line(i, j, i, j + 1, i, j + 2);

            if (i + 2 < 4)
                score_line(i, j, i + 1, j, i + 2, j);

            if (i + 2 < 4 && j + 2 < 4)
                score_line(i, j, i + 1, j + 1, i + 2, j + 2);

            if (i + 2 < 4 && j - 2 >= 0)
                score_line(i, j, i + 1, j - 1, i + 2, j - 2);
        }
    }

    return score;
}

std::optional<bgf::Move<char>> FourByFourSmartPlayer::choose_move()
{
    const bgf::Board<char>* current_board = get_board_ptr();

    if (!current_board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = current_board->clone();

    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    bgf::Player<char> self_probe(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        sim_board->update_board(move);

        int score;

        // Always take an immediate winning move.
        if (sim_board->is_win(self_probe))
        {
            score = 100000;
        }
        else
        {
            // Check whether the opponent has an immediate winning reply.
            std::vector<bgf::Move<char>> opponent_moves =
                sim_board->get_valid_moves(opponent_symbol());

            bool opponent_can_win = false;

            for (const auto& reply : opponent_moves)
            {
                sim_board->update_board(reply);
                if (sim_board->is_win(opponent_probe))
                    opponent_can_win = true;
                sim_board->undo_move(reply);

                if (opponent_can_win)
                    break;
            }

            score = evaluate_board(*sim_board);

            // Strongly avoid moves that allow an immediate opponent win.
            if (opponent_can_win)
                score -= 50000;
        }

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== FourByFourUI ====================

FourByFourUI::FourByFourUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourUI::setup_players()
{
    auto create_player = [this](
        const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourByFourSmartPlayer>(name, symbol);

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
FourByFourUI::get_human_move(const bgf::Player<char>& player)
{
    int fromX, fromY, toX, toY;

    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter FROM row and column, then TO row and column: ";

    while (!(std::cin >> fromX >> fromY >> toX >> toY) ||
           fromX < 0 || fromX > 3 || fromY < 0 || fromY > 3 ||
           toX < 0 || toX > 3 || toY < 0 || toY > 3)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers from 0 to 3: ";
    }

    return bgf::Move<char>(toX, toY, player.get_symbol(), fromX, fromY);
}

void play_four_by_four()
{
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
