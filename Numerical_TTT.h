#include "Numerical_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

// ==================== NumTTT_Board ====================

NumTTT_Board::NumTTT_Board()
    : bgf::Board<int>(3, 3, 0) {
    used.fill(false);
}

bool NumTTT_Board::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) {
        return false;
    }

    if (val < 1 || val > 9 || used[val]) {
        return false;
    }

    bool is_player1_turn = (n_moves % 2 == 0);
    if (is_player1_turn && (val % 2 == 0)) {
        return false;
    }
    if (!is_player1_turn && (val % 2 != 0)) {
        return false;
    }

    board[x][y] = val;
    used[val] = true;
    ++n_moves;
    return true;
}

bool NumTTT_Board::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == 0) {
        return false;
    }

    int stored_val = board[x][y];
    board[x][y] = 0;
    if (stored_val >= 1 && stored_val <= 9) {
        used[stored_val] = false;
    }
    if (val >= 1 && val <= 9) {
        used[val] = false;
    }
    --n_moves;
    return true;
}

bool NumTTT_Board::is_win(const bgf::Player<int>& player) const {
    (void)player;
    for (int i = 0; i < 3; ++i) {
        if (check_line(board[i][0], board[i][1], board[i][2])) return true;
        if (check_line(board[0][i], board[1][i], board[2][i])) return true;
    }

    return check_line(board[0][0], board[1][1], board[2][2]) ||
           check_line(board[0][2], board[1][1], board[2][0]);
}

bool NumTTT_Board::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumTTT_Board::clone() const {
    return std::make_unique<NumTTT_Board>(*this);
}

std::vector<bgf::Move<int>> NumTTT_Board::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> valid;
    if (n_moves >= 9) return valid;

    bool expected_odd = (n_moves % 2 == 0);
    if (is_odd_symbol(symbol) != expected_odd) {
        return valid;
    }

    std::vector<int> avail = get_available_numbers(expected_odd);
    valid.reserve((9 - n_moves) * avail.size());

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == 0) {
                for (int num : avail) {
                    valid.emplace_back(i, j, num);
                }
            }
        }
    }

    return valid;
}

std::vector<int> NumTTT_Board::get_available_numbers(bool is_odd) const {
    std::vector<int> avail;
    for (int num = (is_odd ? 1 : 2); num <= 9; num += 2) {
        if (!used[num]) {
            avail.push_back(num);
        }
    }
    return avail;
}

bool NumTTT_Board::is_odd_symbol(int sym) {
    return (sym % 2 != 0);
}

// ==================== NumTTT_AIPlayer ====================

NumTTT_AIPlayer::NumTTT_AIPlayer(std::string name, int symbol, int depth)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {
}

int NumTTT_AIPlayer::evaluate_board(const NumTTT_Board& sim_board, bool ai_is_odd) const {
    bgf::Player<int> probe(this->name, this->symbol, bgf::PlayerType::AI);
    if (sim_board.is_win(probe)) {
        bool current_turn_is_odd = (sim_board.get_n_moves() % 2 == 0);
        bool last_mover_was_odd = !current_turn_is_odd;
        return (last_mover_was_odd == ai_is_odd) ? 1000 : -1000;
    }

    int score = 0;
    const auto& grid = sim_board.get_board_matrix();

    if (grid[1][1] != 0) {
        bool val_odd = (grid[1][1] % 2 != 0);
        score += (val_odd == ai_is_odd) ? 15 : -15;
    }

    auto score_line = [&](int a, int b, int c) {
        int vals[3] = { a, b, c };
        int sum = a + b + c;
        int zeros = (a == 0) + (b == 0) + (c == 0);

        if (zeros == 0 && sum == 15) {
            return 0;
        }
        if (sum > 15) {
            return -25;
        }
        int line_score = 0;
        for (int v : vals) {
            if (v != 0) {
                bool v_odd = (v % 2 != 0);
                line_score += (v_odd == ai_is_odd) ? 5 : -5;
            }
        }
        return line_score;
    };

    for (int i = 0; i < 3; ++i) {
        score += score_line(grid[i][0], grid[i][1], grid[i][2]);
        score += score_line(grid[0][i], grid[1][i], grid[2][i]);
    }
    score += score_line(grid[0][0], grid[1][1], grid[2][2]);
    score += score_line(grid[0][2], grid[1][1], grid[2][0]);

    return score;
}

int NumTTT_AIPlayer::minimax(NumTTT_Board& sim_board, int depth, int alpha, int beta,
                            bool is_maximizing, bool ai_is_odd) const {
    bgf::Player<int> probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(probe)) {
        bool current_turn_is_odd = (sim_board.get_n_moves() % 2 == 0);
        bool last_mover_was_odd = !current_turn_is_odd;
        return (last_mover_was_odd == ai_is_odd) ? (1000 - depth) : (depth - 1000);
    }

    if (sim_board.is_draw(probe) || depth >= max_depth) {
        return evaluate_board(sim_board, ai_is_odd);
    }

    bool turn_is_odd = (sim_board.get_n_moves() % 2 == 0);
    int turn_symbol = turn_is_odd ? 1 : 2;
    std::vector<bgf::Move<int>> moves = sim_board.get_valid_moves(turn_symbol);

    if (moves.empty()) {
        return evaluate_board(sim_board, ai_is_odd);
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& mv : moves) {
            sim_board.update_board(mv);
            int val = minimax(sim_board, depth + 1, alpha, beta, false, ai_is_odd);
            sim_board.undo_move(mv);

            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& mv : moves) {
            sim_board.update_board(mv);
            int val = minimax(sim_board, depth + 1, alpha, beta, true, ai_is_odd);
            sim_board.undo_move(mv);

            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<int>> NumTTT_AIPlayer::choose_move() {
    const bgf::Board<int>* base = this->get_board_ptr();
    if (!base) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> cloned = base->clone();
    auto* sim_board = dynamic_cast<NumTTT_Board*>(cloned.get());
    if (!sim_board) return std::nullopt;

    bool ai_is_odd = (this->symbol % 2 != 0);
    bool turn_is_odd = (sim_board->get_n_moves() % 2 == 0);
    if (ai_is_odd != turn_is_odd) {
        return std::nullopt;
    }

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

    for (const auto& mv : candidates) {
        sim_board->update_board(mv);
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false, ai_is_odd);
        sim_board->undo_move(mv);

        if (score > best_score) {
            best_score = score;
            best_move = mv;
        }
    }

    return best_move;
}

// ==================== NumTTT_ConsoleUI ====================

NumTTT_ConsoleUI::NumTTT_ConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumTTT_ConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd: 1, 3, 5, 7, 9)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (Even: 2, 4, 6, 8)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_p = [](const std::string& name, int sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<int>> {
        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, sym);
        case bgf::PlayerType::AI:
            return std::make_shared<NumTTT_AIPlayer>(name, sym, 6);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, sym, bgf::PlayerType::HUMAN);
        }
    };

    return {
        make_p(name1, 1, type1),
        make_p(name2, 2, type2)
    };
}

std::optional<bgf::Move<int>> NumTTT_ConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, val;
    bool is_odd = (player.get_symbol() % 2 != 0);

    const NumTTT_Board* b = dynamic_cast<const NumTTT_Board*>(player.get_board_ptr());
    if (b != nullptr) {
        std::vector<int> avail = b->get_available_numbers(is_odd);
        std::cout << player.get_name() << "'s remaining numbers: ";
        for (size_t i = 0; i < avail.size(); ++i) {
            std::cout << avail[i] << (i + 1 < avail.size() ? ", " : "");
        }
        std::cout << "\n";
    }

    std::cout << player.get_name() << ", enter row (0-2), column (0-2), and number: ";
    while (!(std::cin >> x >> y >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter three integers (row, col, number): ";
    }

    return bgf::Move<int>(x, y, val);
}
