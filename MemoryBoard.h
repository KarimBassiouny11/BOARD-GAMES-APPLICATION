#pragma once
#include "BoardGame_Framework.h"
#include <vector>

class MemoryBoard : public bgf::Board<char>
{
protected:
    mutable int x1, y1;
    mutable int x2, y2;
    mutable int x3, y3;
    mutable bool hasWinner = false;

public:
    MemoryBoard(int r = 3, int c = 3, char B = ' ');

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
