#include "Ultimate_TTT.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

// ==================== UltimateTTTBoard ====================

UltimateTTTBoard::UltimateTTTBoard()
    : bgf::Board<char>(9, 9, BLANK), active_sub_board(std::nullopt) {
    for (auto& row : meta_board) {
        row.fill(BLANK);
    }
}

char UltimateTTTBoard::check_sub_board_winner(int sub_r, int sub_c) const {
    const int base_r = sub_r * 3;
    const int base_c = sub_c * 3;

    for (int i = 0; i < 3; ++i) {
        char r0 = board[base_r + i][base_c];
        if (r0 != BLANK && r0 == board[base_r + i][base_c + 1] && r0 == board[base_r + i][base_c + 2]) {
            return r0;
        }
        char c0 = board[base_r][base_c + i];
        if (c0 != BLANK && c0 == board[base_r + 1][base_c + i] && c0 == board[base_r + 2][base_c + i]) {
            return c0;
        }
    }

    char center = board[base_r + 1][base_c + 1];
    if (center != BLANK) {
        if ((board[base_r][base_c] == center && board[base_r + 2][base_c + 2] == center) ||
            (board[base_r][base_c + 2] == center && board[base_r + 2][base_c] == center)) {
            return center;
        }
    }

    return BLANK;
}

bool UltimateTTTBoard::is_sub_board_full(int sub_r, int sub_c) const {
    const int base_r = sub_r * 3;
    const int base_c = sub_c * 3;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[base_r + r][base_c + c] == BLANK) {
                return false;
            }
        }
    }
    return true;
}

bool UltimateTTTBoard::is_sub_board_available(int sub_r, int sub_c) const {
    return meta_board[sub_r][sub_c] == BLANK;
}

bool UltimateTTTBoard::check_meta_win(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if ((meta_board[i][0] == sym && meta_board[i][1] == sym && meta_board[i][2] == sym) ||
            (meta_board[0][i] == sym && meta_board[1][i] == sym && meta_board[2][i] == sym)) {
            return true;
        }
    }
    return (meta_board[0][0] == sym && meta_board[1][1] == sym && meta_board[2][2] == sym) ||
           (meta_board[0][2] == sym && meta_board[1][1] == sym && meta_board[2][0] == sym);
}

bool UltimateTTTBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    const int sub_r = x / 3;
    const int sub_c = y / 3;
    const int cell_r = x % 3;
    const int cell_c = y % 3;

    // Must play in a sub-board that has not already been won or drawn
    if (!is_sub_board_available(sub_r, sub_c)) {
        return false;
    }

    // If an active sub-board is enforced, the move must land inside it
    if (active_sub_board.has_value() &&
        (active_sub_board->first != sub_r || active_sub_board->second != sub_c)) {
        return false;
    }

    // Save snapshot for undo_move()
    history.push_back(MoveSnapshot{ active_sub_board, meta_board[sub_r][sub_c] });

    board[x][y] = sym;
    ++n_moves;

    // Re-evaluate the sub-board where the move was made
    char sub_winner = check_sub_board_winner(sub_r, sub_c);
    if (sub_winner != BLANK) {
        meta_board[sub_r][sub_c] = sub_winner;
    }
    else if (is_sub_board_full(sub_r, sub_c)) {
        meta_board[sub_r][sub_c] = SUB_DRAW;
    }

    // Determine next active sub-board from the local cell coordinates (cell_r, cell_c)
    if (is_sub_board_available(cell_r, cell_c)) {
        active_sub_board = std::make_pair(cell_r, cell_c);
    }
    else {
        // Target sub-board is already won or full -> next player may choose any open sub-board
        active_sub_board = std::nullopt;
    }

    return true;
}

bool UltimateTTTBoard::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || history.empty()) {
        return false;
    }

    const int sub_r = x / 3;
    const int sub_c = y / 3;

    MoveSnapshot snap = history.back();
    history.pop_back();

    board[x][y] = BLANK;
    --n_moves;
    meta_board[sub_r][sub_c] = snap.prev_meta_state;
    active_sub_board = snap.prev_active_sub_board;

    return true;
}

bool UltimateTTTBoard::is_win(const bgf::Player<char>& player) const {
    return check_meta_win(player.get_symbol());
}

bool UltimateTTTBoard::is_draw(const bgf::Player<char>& player) const {
    if (check_meta_win('X') || check_meta_win('O')) {
        return false;
    }
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (meta_board[r][c] == BLANK) {
                return false;
            }
        }
    }
    return true;
}

std::unique_ptr<bgf::Board<char>> UltimateTTTBoard::clone() const {
    return std::make_unique<UltimateTTTBoard>(*this);
}

std::vector<bgf::Move<char>> UltimateTTTBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (check_meta_win('X') || check_meta_win('O')) {
        return moves;
    }

    auto collect_sub_board = [&](int sub_r, int sub_c) {
        if (!is_sub_board_available(sub_r, sub_c)) return;
        const int base_r = sub_r * 3;
        const int base_c = sub_c * 3;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (board[base_r + r][base_c + c] == BLANK) {
                    moves.emplace_back(base_r + r, base_c + c, symbol);
                }
            }
        }
    };

    if (active_sub_board.has_value()) {
        collect_sub_board(active_sub_board->first, active_sub_board->second);
    }
    else {
        for (int sr = 0; sr < 3; ++sr) {
            for (int sc = 0; sc < 3; ++sc) {
                collect_sub_board(sr, sc);
            }
        }
    }

    return moves;
}

// ==================== UltimateTTTAIPlayer ====================

UltimateTTTAIPlayer::UltimateTTTAIPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {
}

char UltimateTTTAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int UltimateTTTAIPlayer::evaluate_board(const UltimateTTTBoard& sim_board) const {
    const char me = this->symbol;
    const char opp = opponent_symbol();

    bgf::Player<char> self_probe(this->name, me, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opp, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10000;
    if (sim_board.is_win(opp_probe)) return -10000;

    int score = 0;
    // Center and corner weights on the 3x3 meta-board
    static constexpr int weights[3][3] = {
        { 3, 2, 3 },
        { 2, 4, 2 },
        { 3, 2, 3 }
    };

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            char m = sim_board.get_meta_cell(r, c);
            if (m == me) score += 25 * weights[r][c];
            else if (m == opp) score -= 25 * weights[r][c];
        }
    }

    return score;
}

int UltimateTTTAIPlayer::minimax(UltimateTTTBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10000;
    if (sim_board.is_draw(self_probe) || depth >= max_depth) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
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
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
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

std::optional<bgf::Move<char>> UltimateTTTAIPlayer::choose_move() {
    const bgf::Board<char>* base_board = this->get_board_ptr();
    if (!base_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = base_board->clone();
    auto* sim_board = dynamic_cast<UltimateTTTBoard*>(cloned.get());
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

// ==================== UltimateTTTConsoleUI ====================

UltimateTTTConsoleUI::UltimateTTTConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void UltimateTTTConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.size() != 9 || matrix[0].size() != 9) {
        bgf::ConsoleUI<char>::display_board_matrix(matrix);
        return;
    }

    std::cout << "
       Sub-col 0       Sub-col 1       Sub-col 2
";
    std::cout << "       0   1   2       0   1   2       0   1   2
";
    std::cout << "    +-------------+ +-------------+ +-------------+
";

    for (int r = 0; r < 9; ++r) {
        if (r > 0 && r % 3 == 0) {
            std::cout << "    +-------------+ +-------------+ +-------------+
";
            std::cout << "    +-------------+ +-------------+ +-------------+
";
        }
        std::cout << " " << r << "  |";
        for (int c = 0; c < 9; ++c) {
            if (c > 0 && c % 3 == 0) {
                std::cout << " |";
            }
            std::cout << " " << matrix[r][c] << " |";
        }
        std::cout << "  (Sub-row " << (r / 3) << ", Cell-row " << (r % 3) << ")
";
        if (r % 3 != 2) {
            std::cout << "    |---+---+---| |---+---+---| |---+---+---|
";
        }
    }
    std::cout << "    +-------------+ +-------------+ +-------------+

";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> UltimateTTTConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<UltimateTTTAIPlayer>(name, symbol, 3);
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

std::optional<bgf::Move<char>> UltimateTTTConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const auto* uttt_board = dynamic_cast<const UltimateTTTBoard*>(player.get_board_ptr());
    std::optional<std::pair<int, int>> active = uttt_board ? uttt_board->get_active_sub_board() : std::nullopt;

    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << ")";
        if (active.has_value()) {
            std::cout << " [Required sub-board: (" << active->first << ", " << active->second << ")]";
        }
        else {
            std::cout << " [Any open sub-board]";
        }
        std::cout << "
Enter (sub_row sub_col cell_row cell_col) each from 0 to 2: ";

        std::string line;
        if (!std::getline(std::cin >> std::ws, line)) {
            return std::nullopt;
        }

        std::istringstream iss(line);
        int sub_r = 0, sub_c = 0, cell_r = 0, cell_c = 0;
        std::string extra;

        if (!(iss >> sub_r >> sub_c >> cell_r >> cell_c) || (iss >> extra)) {
            std::cout << "Invalid format. Enter 4 numbers separated by spaces (e.g., 1 1 0 2).
";
            continue;
        }

        if (sub_r < 0 || sub_r > 2 || sub_c < 0 || sub_c > 2 ||
            cell_r < 0 || cell_r > 2 || cell_c < 0 || cell_c > 2) {
            std::cout << "Out of range. Each number must be between 0 and 2.
";
            continue;
        }

        if (active.has_value() && (sub_r != active->first || sub_c != active->second)) {
            std::cout << "Invalid sub-board. You must play inside sub-board ("
                      << active->first << ", " << active->second << ").
";
            continue;
        }

        const int row = sub_r * 3 + cell_r;
        const int col = sub_c * 3 + cell_c;

        if (uttt_board && (!uttt_board->in_bounds(row, col) || uttt_board->get_cell(row, col) != ' ')) {
            std::cout << "Cell is already occupied or sub-board is closed. Choose another cell.
";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
