#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourByFourTTTBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    struct MoveSnapshot {
        int from_x;
        int from_y;
        char moved_symbol;
    };
    std::vector<MoveSnapshot> history;

    bool is_orthogonal_adjacent(int from_x, int from_y, int to_x, int to_y) const;
    bool check_win_symbol(char sym) const;

public:
    FourByFourTTTBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourTTTAIPlayer : public bgf::Player<char> {
private:
    int max_depth;

    char opponent_symbol() const;
    int evaluate_board(const FourByFourTTTBoard& sim_board) const;
    int minimax(FourByFourTTTBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    FourByFourTTTAIPlayer(std::string name, char symbol, int depth = 4);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FourByFourTTTConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourTTTConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
