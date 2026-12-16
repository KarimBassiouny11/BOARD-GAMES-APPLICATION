#include "Infinity_Game.h"

#include <algorithm>
#include <array>
#include <limits>
#include <iostream>

namespace
{
    const std::array<std::array<std::pair<int, int>, 3>, 8> winningLines = {{
        {{{0, 0}, {0, 1}, {0, 2}}},
        {{{1, 0}, {1, 1}, {1, 2}}},
        {{{2, 0}, {2, 1}, {2, 2}}},
        {{{0, 0}, {1, 0}, {2, 0}}},
        {{{0, 1}, {1, 1}, {2, 1}}},
        {{{0, 2}, {1, 2}, {2, 2}}},
        {{{0, 0}, {1, 1}, {2, 2}}},
        {{{0, 2}, {1, 1}, {2, 0}}}
    }};
}

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, ' ')
{
}

bool InfinityBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, column))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    // The selected cell must be empty before the oldest mark is removed.
    if (board[row][column] != ' ')
        return false;

    std::optional<Mark> removedMark = std::nullopt;

    // Once six marks are on the board, remove the oldest before adding the new one.
    if (moveOrder.size() == 6)
    {
        removedMark = moveOrder.front();
        board[removedMark->row][removedMark->column] = ' ';
        moveOrder.pop_front();
    }

    board[row][column] = symbol;
    moveOrder.push_back({row, column, symbol});
    removedHistory.push_back(removedMark);
    ++n_moves;

    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move)
{
    if (moveOrder.empty() || removedHistory.empty())
        return false;

    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();

    const Mark& latestMark = moveOrder.back();
    if (latestMark.row != row || latestMark.column != column || latestMark.symbol != symbol)
        return false;

    board[row][column] = ' ';
    moveOrder.pop_back();

    // Restore the mark that was removed when this move was originally applied.
    if (removedHistory.back().has_value())
    {
        Mark oldMark = *removedHistory.back();
        board[oldMark.row][oldMark.column] = oldMark.symbol;
        moveOrder.push_front(oldMark);
    }

    removedHistory.pop_back();
    --n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (const auto& line : winningLines)
    {
        bool sameSymbol = true;

        for (const auto& cell : line)
        {
            if (board[cell.first][cell.second] != symbol)
            {
                sameSymbol = false;
                break;
            }
        }

        if (sameSymbol)
            return true;
    }

    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const
{
    // Infinity Tic-Tac-Toe does not end by filling the board.
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const
{
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < rows; ++row)
    {
        for (int column = 0; column < columns; ++column)
        {
            if (board[row][column] == ' ')
                moves.emplace_back(row, column, symbol);
        }
    }

    return moves;
}

InfinitySmartPlayer::InfinitySmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

char InfinitySmartPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

int InfinitySmartPlayer::evaluate_board(const bgf::Board<char>& current) const
{
    const auto& matrix = current.get_board_matrix();
    char otherSymbol = opponent_symbol();
    int score = 0;

    for (const auto& line : winningLines)
    {
        int ownCount = 0;
        int opponentCount = 0;

        for (const auto& cell : line)
        {
            char value = matrix[cell.first][cell.second];
            if (value == symbol)
                ++ownCount;
            else if (value == otherSymbol)
                ++opponentCount;
        }

        // A line containing both symbols cannot become a winning line.
        if (ownCount > 0 && opponentCount > 0)
            continue;

        if (ownCount == 1) score += 2;
        else if (ownCount == 2) score += 15;

        if (opponentCount == 1) score -= 2;
        else if (opponentCount == 2) score -= 15;
    }

    return score;
}

int InfinitySmartPlayer::minimax(bgf::Board<char>& current, int depth,
                                 char currentSymbol, char rootSymbol,
                                 bool maximizing, int alpha, int beta) const
{
    bgf::Player<char> rootPlayer("AI", rootSymbol, bgf::PlayerType::AI);
    bgf::Player<char> opponentPlayer("Opponent", opponent_symbol(), bgf::PlayerType::AI);

    if (current.is_win(rootPlayer))
        return 10000 + depth;

    if (current.is_win(opponentPlayer))
        return -10000 - depth;

    if (depth == 0)
        return evaluate_board(current);

    std::vector<bgf::Move<char>> moves = current.get_valid_moves(currentSymbol);
    if (moves.empty())
        return evaluate_board(current);

    char nextSymbol = (currentSymbol == 'X') ? 'O' : 'X';

    if (maximizing)
    {
        int bestScore = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            if (!current.update_board(move))
                continue;

            int score = minimax(current, depth - 1, nextSymbol, rootSymbol,
                                false, alpha, beta);
            current.undo_move(move);

            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha)
                break;
        }

        return bestScore;
    }
    else
    {
        int bestScore = std::numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            if (!current.update_board(move))
                continue;

            int score = minimax(current, depth - 1, nextSymbol, rootSymbol,
                                true, alpha, beta);
            current.undo_move(move);

            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha)
                break;
        }

        return bestScore;
    }
}

std::optional<bgf::Move<char>> InfinitySmartPlayer::choose_move()
{
    const bgf::Board<char>* originalBoard = get_board_ptr();
    if (!originalBoard)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> simulation = originalBoard->clone();
    if (!simulation)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves = simulation->get_valid_moves(symbol);
    if (moves.empty())
        return std::nullopt;

    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove = std::nullopt;
    char otherSymbol = opponent_symbol();

    for (const auto& move : moves)
    {
        if (!simulation->update_board(move))
            continue;

        int score = minimax(*simulation, 5, otherSymbol, symbol, false,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max());

        simulation->undo_move(move);

        if (score > bestScore)
        {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i)
    {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string label = (i == 0) ? "Player 1 (X)" : "Player 2 (O)";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<InfinitySmartPlayer>(name, symbol);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
    }

    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(
    const bgf::Player<char>& player)
{
    int row, column;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    if (!(std::cin >> row >> column))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}

void play_infinity()
{
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
