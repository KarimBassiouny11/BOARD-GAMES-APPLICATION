#include "BoardGame_Framework.h"

#include "XO_Game.h"
#include "MemoryBoard.h"
#include "Numerical_Game.h"
#include "SUS_Game.h"
#include "FourInARow.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Infinity_Game.h"

#include <iostream>
#include <limits>
#include <memory>


void play_memory()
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

void play_sus()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row()
{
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

// ==================== Main Menu ====================

int main()
{
    while (true)
    {
        std::cout
            << "\n========================================\n"
            << "          FCAI BOARD GAMES\n"
            << "========================================\n"
            << "  1. Classic XO (3x3)\n"
            << "  2. Memory XO\n"
            << "  3. Numerical XO\n"
            << "  4. SUS\n"
            << "  5. Four in a Row\n"
            << "  6. Five by Five Tic-Tac-Toe\n"
            << "  7. Word Tic-Tac-Toe\n"
            << "  8. Diamond\n"
            << "  9. Misere XO\n"
            << " 10. Four by Four Tic-Tac-Toe\n"
            << " 11. Pyramid Tic-Tac-Toe\n"
            << " 12. Infinity\n"
            << "----------------------------------------\n"
            << "  0. Exit\n"
            << "========================================\n"
            << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice))
        {
            std::cout << "Please enter a number from the menu.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
        {
            std::cout << "Thanks for playing!\n";
            break;
        }

        std::cout << '\n';

        switch (choice)
        {
        case 1:
        {
            auto ui = std::make_shared<XOConsoleUI>();
            auto board = std::make_shared<XOBoard>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 2:
            play_memory();
            break;

        case 3:
            play_numerical();
            break;

        case 4:
            play_sus();
            break;

        case 5:
            play_four_in_a_row();
            break;

        case 6:
            play_five_by_five();
            break;

        case 7:
            play_word();
            break;

        case 8:
            play_diamond();
            break;

        case 9:
            play_misere();
            break;

        case 10:
            play_four_by_four();
            break;

        case 11:
            play_pyramid();
            break;

        case 12:
            play_infinity();
            break;

        default:
            std::cout << "Invalid choice. Please choose a number from 0 to 12.\n";
            break;
        }

        std::cout << "\nReturning to the main menu...\n";
    }

    return 0;
}
