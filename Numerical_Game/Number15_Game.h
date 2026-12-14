#pragma once

#include "BoardGame_Framework.h"  // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Number15Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool used[10]{};
    char last_mover = ' ';
    std::vector<char> previous_movers;

    bool has_15_line() const;

public:
    Number15Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>>
        get_valid_moves(char symbol) const override;
};


class Number15MinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;

    int minimax(
        Number15Board& sim_board,
        int depth,
        char turn
    ) const;

public:
    Number15MinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class Number15ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Number15ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};