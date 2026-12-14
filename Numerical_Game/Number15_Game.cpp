#include "Number15_Game.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>


// ==================== Number15Board ====================

Number15Board::Number15Board()
    : bgf::Board<char>(3, 3, BLANK) {
}



bool Number15Board::has_15_line() const {


    for (int i = 0; i < 3; i++) {
        int sum = 0;

        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK)
                break;

            sum += board[i][j] - '0';
        }

        if (board[i][0] != BLANK &&
            board[i][1] != BLANK &&
            board[i][2] != BLANK &&
            sum == 15)
            return true;
    }

   
    for (int j = 0; j < 3; j++) {
        int sum = 0;

        for (int i = 0; i < 3; i++) {
            if (board[i][j] == BLANK)
                break;

            sum += board[i][j] - '0';
        }

        if (board[0][j] != BLANK &&
            board[1][j] != BLANK &&
            board[2][j] != BLANK &&
            sum == 15)
            return true;
    }

    
    if (board[0][0] != BLANK &&
        board[1][1] != BLANK &&
        board[2][2] != BLANK) {

        int sum =
            (board[0][0] - '0') +
            (board[1][1] - '0') +
            (board[2][2] - '0');

        if (sum == 15)
            return true;
    }

    
    if (board[0][2] != BLANK &&
        board[1][1] != BLANK &&
        board[2][0] != BLANK) {

        int sum =
            (board[0][2] - '0') +
            (board[1][1] - '0') +
            (board[2][0] - '0');

        if (sum == 15)
            return true;
    }

    return false;
}



bool Number15Board::update_board(
    const bgf::Move<char>& move
) {
    int x = move.get_x();
    int y = move.get_y();
    char number = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (number < '1' || number > '9')
        return false;

    if (board[x][y] != BLANK)
        return false;

    int value = number - '0';

    if (used[value])
        return false;

    previous_movers.push_back(last_mover);

    board[x][y] = number;
    used[value] = true;

    last_mover = (value % 2 == 1) ? 'O' : 'E';

    n_moves++;

    return true;
}



bool Number15Board::undo_move(
    const bgf::Move<char>& move
) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    char number = board[x][y];

    if (number == BLANK)
        return false;

    used[number - '0'] = false;
    board[x][y] = BLANK;

    n_moves--;

    if (!previous_movers.empty()) {
        last_mover = previous_movers.back();
        previous_movers.pop_back();
    }
    else {
        last_mover = ' ';
    }

    return true;
}



bool Number15Board::is_win(
    const bgf::Player<char>& player
) const {

    return has_15_line() &&
           last_mover == player.get_symbol();
}



bool Number15Board::is_draw(
    const bgf::Player<char>& player
) const {

    return n_moves == 9 && !has_15_line();
}



std::vector<bgf::Move<char>>
Number15Board::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int number = 1; number <= 9; number++) {

        bool correct_parity =
            (symbol == 'O' && number % 2 == 1) ||
            (symbol == 'E' && number % 2 == 0);

        if (!correct_parity || used[number])
            continue;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (board[i][j] == BLANK) {
                    moves.emplace_back(
                        i, j, static_cast<char>('0' + number)
                    );
                }
            }
        }
    }

    return moves;
}



std::unique_ptr<bgf::Board<char>>
Number15Board::clone() const {

    return std::make_unique<Number15Board>(*this);
}


// ==================== Number15MinimaxPlayer ====================

Number15MinimaxPlayer::Number15MinimaxPlayer(
    std::string name,
    char symbol
)
    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI
    ) {
}


char Number15MinimaxPlayer::opponent_symbol() const {

    return (this->symbol == 'O') ? 'E' : 'O';
}



int Number15MinimaxPlayer::minimax(
    Number15Board& sim_board,
    int depth,
    char turn
) const {

    bgf::Player<char> odd_probe(
        "Odd", 'O', bgf::PlayerType::HUMAN
    );

    bgf::Player<char> even_probe(
        "Even", 'E', bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(odd_probe))
        return (this->symbol == 'O') ? 10 - depth : depth - 10;

    if (sim_board.is_win(even_probe))
        return (this->symbol == 'E') ? 10 - depth : depth - 10;

    if (sim_board.is_draw(odd_probe))
        return 0;

    auto moves = sim_board.get_valid_moves(turn);

    if (moves.empty())
        return 0;

    bool maximizing = (turn == this->symbol);

    int best_score = maximizing ? -1000 : 1000;

    for (const auto& move : moves) {

        if (!sim_board.update_board(move))
            continue;

        char next_turn =
            (turn == 'O') ? 'E' : 'O';

        int score = minimax(
            sim_board,
            depth + 1,
            next_turn
        );

        sim_board.undo_move(move);

        if (maximizing)
            best_score = std::max(best_score, score);
        else
            best_score = std::min(best_score, score);
    }

    return best_score;
}



std::optional<bgf::Move<char>>
Number15MinimaxPlayer::choose_move() {

    const Number15Board* original =
        dynamic_cast<const Number15Board*>(
            this->get_board_ptr()
        );

    if (!original)
        return std::nullopt;

    auto copy = original->clone();

    auto* sim_board =
        dynamic_cast<Number15Board*>(copy.get());

    if (!sim_board)
        return std::nullopt;

    auto moves = sim_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = -1000;

    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {

        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board,
            1,
            opponent_symbol()
        );

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


// ==================== Number15ConsoleUI ====================


Number15ConsoleUI::Number15ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}



std::array<std::shared_ptr<bgf::Player<char>>, 2>
Number15ConsoleUI::setup_players() {

    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        auto type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        if (type == bgf::PlayerType::AI) {
            return std::make_shared<Number15MinimaxPlayer>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    std::cout << "\nPlayer 1 uses ODD numbers.\n";
    std::cout << "Player 2 uses EVEN numbers.\n\n";

    return {
        create_player("Player 1 (Odd)", 'O'),
        create_player("Player 2 (Even)", 'E')
    };
}



std::optional<bgf::Move<char>>
Number15ConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int row, col, number;

    std::cout << "\n" << player.get_name()
              << " - ";

    if (player.get_symbol() == 'O')
        std::cout << "Choose an ODD number (1,3,5,7,9)\n";
    else
        std::cout << "Choose an EVEN number (2,4,6,8)\n";

    std::cout << "Enter row, column and number: ";

    if (!(std::cin >> row >> col >> number)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return std::nullopt;
    }

    if (number < 1 || number > 9)
        return std::nullopt;

    if (player.get_symbol() == 'O' && number % 2 == 0)
        return std::nullopt;

    if (player.get_symbol() == 'E' && number % 2 != 0)
        return std::nullopt;

    return bgf::Move<char>(
        row,
        col,
        static_cast<char>('0' + number)
    );
}