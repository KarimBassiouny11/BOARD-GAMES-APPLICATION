#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

// Word Tic-Tac-Toe board
class WordBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;

    void load_dictionary();
    bool is_valid_word(const std::string& word) const;
    int count_possible_words() const;

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const;

    // Number of dictionary words that still match the current rows/columns/diagonals.
    int evaluate_position() const;
};

// Smart AI for Word Tic-Tac-Toe
class WordSmartPlayer : public bgf::Player<char>
{
public:
    WordSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char>
{
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};
