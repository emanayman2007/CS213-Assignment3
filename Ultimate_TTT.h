#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class UltimateTTTBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char SUB_DRAW = 'D';

    // Tracks the status of each 3x3 sub-board:
    // ' ' = active/open, 'X' = won by X, 'O' = won by O, 'D' = drawn (full with no winner)
    std::array<std::array<char, 3>, 3> meta_board;

    // Required sub-board (sub_r, sub_c) for the next move, or std::nullopt if any open sub-board is allowed
    std::optional<std::pair<int, int>> active_sub_board;

    // History stack to support undo_move() cleanly (stores previous active_sub_board and previous meta state)
    struct MoveSnapshot {
        std::optional<std::pair<int, int>> prev_active_sub_board;
        char prev_meta_state;
    };
    std::vector<MoveSnapshot> history;

    char check_sub_board_winner(int sub_r, int sub_c) const;
    bool is_sub_board_full(int sub_r, int sub_c) const;
    bool is_sub_board_available(int sub_r, int sub_c) const;
    bool check_meta_win(char sym) const;

public:
    UltimateTTTBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::optional<std::pair<int, int>> get_active_sub_board() const { return active_sub_board; }
    char get_meta_cell(int sub_r, int sub_c) const { return meta_board[sub_r][sub_c]; }
};

class UltimateTTTAIPlayer : public bgf::Player<char> {
private:
    int max_depth;

    char opponent_symbol() const;
    int evaluate_board(const UltimateTTTBoard& sim_board) const;
    int minimax(UltimateTTTBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    UltimateTTTAIPlayer(std::string name, char symbol, int depth = 3);

    std::optional<bgf::Move<char>> choose_move() override;
};

class UltimateTTTConsoleUI : public bgf::ConsoleUI<char> {
public:
    UltimateTTTConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
