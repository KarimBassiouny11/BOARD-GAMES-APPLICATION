#pragma once

#include "BoardGame_Framework.h"
#include <deque>
#include <optional>
#include <vector>

class InfinityBoard : public bgf::Board<char>
{
private:
    struct Mark
    {
        int row;
        int column;
        char symbol;
    };

    // Keeps the marks in the order they were placed (oldest at the front).
    std::deque<Mark> moveOrder;

    // Stores the mark removed by each move, so undo_move() can restore it.
    std::vector<std::optional<Mark>> removedHistory;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinitySmartPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int evaluate_board(const bgf::Board<char>& current) const;
    int minimax(bgf::Board<char>& current, int depth, char currentSymbol,
                char rootSymbol, bool maximizing, int alpha, int beta) const;

public:
    InfinitySmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char>
{
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};

void play_infinity();
