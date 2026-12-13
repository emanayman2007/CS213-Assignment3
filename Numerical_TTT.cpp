#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class NumTTT_Board : public bgf::Board<int> {
private:
    std::array<bool, 10> used{};

    bool check_line(int a, int b, int c) const {
        return (a != 0 && b != 0 && c != 0 && (a + b + c == 15));
    }

public:
    NumTTT_Board();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    std::vector<int> get_available_numbers(bool is_odd) const;
    static bool is_odd_symbol(int sym);
};

class NumTTT_ConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumTTT_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
