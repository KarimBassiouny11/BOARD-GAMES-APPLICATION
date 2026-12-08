#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <optional>
using namespace std;

using namespace std ;
numerical_Board::numerical_Board() : bgf::Board<int>(3, 3, BLANK) {} 
bool numerical_Board::update_board(const bgf::Move<int>& move){
    int x= move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();
    if(! (1<=num && num<=9)){
        return false;
    }

    if(!in_bounds(x,y)||  board[x][y]!=0){
        return false;
    }
    
    for(int i =0; i<rows;i++){
        for(int j=0;j<columns;j++){
            if( board[i][j]==num){
                return false;
            }

        }
    }
    if((n_moves%2 ==0 && num%2==0) || (n_moves%2!=0 && num%2 !=0) ){
        return false;
    }
    board[x][y]=num;
    n_moves++;
    return true;
    


}
bool numerical_Board:: is_win(const bgf::Player<int>& player) const{
    
    for(int i=0;i<rows;i++){
        if(board[i][0]+board[i][1]+board[i][2]==15 && board[i][0]!=0 && board[i][1]!=0&& board[i][2]!=0 ){
            return true;
        }
    }
    for(int j=0;j<columns;j++){
        if(board[0][j]+board[1][j]+board[2][j]==15 && board[0][j]!=0 && board[1][j]!=0 && board[2][j]!=0 ){
            return true;
        }
    }
        
    if(board[0][0]+board[1][1]+board[2][2]==15 && board[0][0]!=0 && board[1][1]!=0 && board[2][2]!=0){
        return true;
    }
    if(board[0][2]+board[1][1]+board[2][0]==15 && board[0][2]!=0 && board[1][1]!=0 && board[2][0]!=0){
        return true;
    }


    return false;

}
bool numerical_Board::is_draw(const bgf::Player<int>& player) const{
    if (n_moves==9 && !is_win(player)){
        return true;
    }
    else{
        return false;

    }
        
    

}
std::vector<bgf::Move<int>> numerical_Board::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    for (int num = 1; num <= 9; num++) {

        if ((n_moves % 2 == 0 && num % 2 == 0) ||
            (n_moves % 2 != 0 && num % 2 != 0)) {
            continue;
        }

        bool used = false;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (board[i][j] == num) {
                    used = true;
                }
            }
        }

        if (used) {
            continue;
        }

    
    
    for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
        if (board[i][j] == BLANK) {
            moves.emplace_back(i, j, num);
            }
        }
    }
}

return moves;
}



NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, int symbol)
        -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = prompt_player_name(label);

        int choice;

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n"
                  << "> ";

        while (!(std::cin >> choice) || choice < 1 || choice > 2)
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
        {
            return std::make_shared<bgf::RandomPlayer<int>>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<int>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)
    };
}

std::optional<bgf::Move<int>>
NumericalConsoleUI::get_human_move(const bgf::Player<int>& player)
{
    int x, y, number;

    std::cout << "\n" << player.get_name()
              << ", enter row, column and number (0-2, 1-9): ";

    while (!(std::cin >> x >> y >> number) ||
           x < 0 || x > 2 ||
           y < 0 || y > 2 ||
           number < 1 || number > 9)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter row (0-2), column (0-2), "
                     "and number (1-9): ";
    }

    return bgf::Move<int>(x, y, number);
}

    





