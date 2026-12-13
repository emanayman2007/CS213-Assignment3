#include "FourByFour_TTT.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

// ==================== FourByFourTTTBoard ====================

FourByFourTTTBoard::FourByFourTTTBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    // Initial standard alternating arrangement on row 0 and row 3:
    // Row 0: X O X O
    // Row 3: O X O X
    board[0][0] = 'X';
    board[0][1] = 'O';
    board[0][2] = 'X';
    board[0][3] = 'O';

    board[3][0] = 'O';
    board[3][1] = 'X';
    board[3][2] = 'O';
    board[3][3] = 'X';
}

bool FourByFourTTTBoard::is_orthogonal_adjacent(int from_x, int from_y, int to_x, int to_y) const {
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) {
        return false;
    }
    int dx = std::abs(from_x - to_x);
    int dy = std::abs(from_y - to_y);
    return (dx + dy == 1);
}

bool FourByFourTTTBoard::check_win_symbol(char sym) const {
    // Any 3 in a row horizontally or vertically across the 4x4 board
    for (int i = 0; i < 4; ++i) {
        for (int start = 0; start <= 1; ++start) {
            if (board[i][start] == sym && board[i][start + 1] == sym && board[i][start + 2] == sym) {
                return true;
            }
            if (board[start][i] == sym && board[start + 1][i] == sym && board[start + 2][i] == sym) {
                return true;
            }
        }
    }

    // Any 3 in a row diagonally (all 3-cell diagonal segments inside 4x4)
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                return true;
            }
        }
        for (int c = 2; c < 4; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourTTTBoard::update_board(const bgf::Move<char>& move) {
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!move.has_origin()) {
        return false;
    }

    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();

    if (!is_orthogonal_adjacent(from_x, from_y, to_x, to_y)) {
        return false;
    }
    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK) {
        return false;
    }

    history.push_back(MoveSnapshot{ from_x, from_y, sym });
    board[to_x][to_y] = sym;
    board[from_x][from_y] = BLANK;
    ++n_moves;
    return true;
}

bool FourByFourTTTBoard::undo_move(const bgf::Move<char>& move) {
    int to_x = move.get_x();
    int to_y = move.get_y();

    if (!in_bounds(to_x, to_y) || history.empty()) {
        return false;
    }

    MoveSnapshot snap = history.back();
    int from_x = move.has_origin() ? *move.get_from_x() : snap.from_x;
    int from_y = move.has_origin() ? *move.get_from_y() : snap.from_y;

    if (!in_bounds(from_x, from_y) || board[to_x][to_y] == BLANK || board[from_x][from_y] != BLANK) {
        return false;
    }

    history.pop_back();
    board[from_x][from_y] = board[to_x][to_y];
    board[to_x][to_y] = BLANK;
    --n_moves;
    return true;
}

bool FourByFourTTTBoard::is_win(const bgf::Player<char>& player) const {
    return check_win_symbol(player.get_symbol());
}

bool FourByFourTTTBoard::is_draw(const bgf::Player<char>& player) const {
    if (check_win_symbol('X') || check_win_symbol('O')) {
        return false;
    }
    // If current player has no valid moves, they cannot move (loss/stalemate condition)
    if (get_valid_moves(player.get_symbol()).empty()) {
        return false;
    }
    // Draw if game stretches past a high move cap without a winner
    return n_moves >= 60;
}

std::unique_ptr<bgf::Board<char>> FourByFourTTTBoard::clone() const {
    return std::make_unique<FourByFourTTTBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourTTTBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    static constexpr int dr[4] = { -1, 1, 0, 0 };
    static constexpr int dc[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == symbol) {
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                        moves.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }
    }

    return moves;
}

// ==================== FourByFourTTTAIPlayer ====================

FourByFourTTTAIPlayer::FourByFourTTTAIPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {
}

char FourByFourTTTAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourByFourTTTAIPlayer::evaluate_board(const FourByFourTTTBoard& sim_board) const {
    const char me = this->symbol;
    const char opp = opponent_symbol();

    bgf::Player<char> self_probe(this->name, me, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opp, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10000;
    if (sim_board.is_win(opp_probe)) return -10000;

    int score = 0;
    // Slight preference for central 2x2 cells (1..2, 1..2) and mobility
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            int pos_bonus = (r >= 1 && r <= 2 && c >= 1 && c <= 2) ? 10 : 3;
            if (sim_board.get_cell(r, c) == me) score += pos_bonus;
            else if (sim_board.get_cell(r, c) == opp) score -= pos_bonus;
        }
    }

    score += static_cast<int>(sim_board.get_valid_moves(me).size()) * 4;
    score -= static_cast<int>(sim_board.get_valid_moves(opp).size()) * 4;
    return score;
}

int FourByFourTTTAIPlayer::minimax(FourByFourTTTBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10000;
    if (sim_board.is_draw(self_probe) || depth >= max_depth) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        auto my_moves = sim_board.get_valid_moves(this->symbol);
        if (my_moves.empty()) return depth - 10000;

        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : my_moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        auto opp_moves = sim_board.get_valid_moves(opponent_symbol());
        if (opp_moves.empty()) return 10000 - depth;

        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : opp_moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FourByFourTTTAIPlayer::choose_move() {
    const bgf::Board<char>* base_board = this->get_board_ptr();
    if (!base_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = base_board->clone();
    auto* sim_board = dynamic_cast<FourByFourTTTBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== FourByFourTTTConsoleUI ====================

FourByFourTTTConsoleUI::FourByFourTTTConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourTTTConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourTTTAIPlayer>(name, symbol, 4);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourByFourTTTConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x = 0, from_y = 0, to_x = 0, to_y = 0;
    std::cout << "
" << player.get_name() << " (" << player.get_symbol()
              << "), enter source (from_r from_c) and destination (to_r to_c) in 0..3: ";

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y) ||
           from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ||
           to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '
');
        std::cout << "Invalid input. Enter 4 numbers (from_r from_c to_r to_c) between 0 and 3: ";
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}
