#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>

// 5x5 Tic-Tac-Toe board
class FiveByFiveBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int count_sequences(char symbol) const;

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // Used by Smart AI to evaluate a board position.
    int evaluate_position(char symbol) const;
};

// Smart AI for 5x5 game
class FiveByFiveSmartPlayer : public bgf::Player<char>
{
public:
    FiveByFiveSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};
