#include "BoardGame_Framework.h"
#include "MemoryBoard.h"
#include "XO_Game.h"
#include <iostream>
#include <memory>
#include <array>
#include <limits>
#include "Numerical_Game.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow.h"


void memory()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<numerical_Board>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five()
{
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word()
{
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Memory X-O (3x3)\n"
            << "2. Numerical X-O (3x3)\n"
            << "3. SUS (3x3)\n"
            << "4. Four in a Row (6x7)\n"            
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            memory();
            break;
        case 2:
            play_numerical();
            break;
        case 3:
            std:: cout << "\n";
             play_sus();
             break;

        case 4:
            std:: cout << "\n";
             play_four_in_a_row();
             break;    
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}