#include "BoardGame_Framework.h"
#include "XO_Game/XO_Game.h"
#include "SUS_Game/SUS_Game.h"
#include "Numerical_Game/Number15_Game.h"
#include "FourInARow/four-in-a-row_Game.h"
#include <iostream>
#include <memory>



void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << "\n========== FINAL SCORE ==========\n";
    std::cout << "Player S: " << board->get_score('S') << " points\n";
    std::cout << "Player U: " << board->get_score('U') << " points\n";

    if (board->get_score('S') > board->get_score('U')) {
        std::cout << "Player S wins!\n";
    }
    else if (board->get_score('U') > board->get_score('S')) {
        std::cout << "Player U wins!\n";
    }
    else {
        std::cout << "It's a draw!\n";
    }

    std::cout << "=================================\n";
}

void play_number15() {

    auto ui = std::make_shared<Number15ConsoleUI>();
    auto board = std::make_shared<Number15Board>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}


void play_FourInARow() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   zo2la Board Games Menu\n"
            << "==============================\n"
            << "1. XO Classic Game (3x3)\n"
            << "2. SUS Game (3x3)\n"
            << "3. Number15 Game (3x3)\n"
            << "4. Four-in-a-Row Game (6x7)\n"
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
          play_xo();
          break;
        case 2:
           play_sus();
           break;
        case 3:
          play_number15();
           break;
        case 4:
            play_FourInARow();
            break;
        }
    }
    return 0;
}