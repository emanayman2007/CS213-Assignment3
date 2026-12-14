#include "Diamond_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_diamond_cell(r, c)) {
                board[r][c] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int x, int y) const {
    return in_bounds(x, y) && (std::abs(x - 2) + std::abs(y - 2) <= 2);
}

std::vector<DiamondBoard::LineSegment> DiamondBoard::collect_lines(char s, int len) const {
    std::vector<LineSegment> result;
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int dir = 0; dir < 4; ++dir) {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                std::vector<std::pair<int, int>> seg;
                bool ok = true;

                for (int k = 0; k < len; ++k) {
                    int nr = r + k * dr[dir];
                    int nc = c + k * dc[dir];
                    if (!is_diamond_cell(nr, nc) || board[nr][nc] != s) {
                        ok = false;
                        break;
                    }
                    seg.emplace_back(nr, nc);
                }

                if (ok) {
                    result.push_back({ dir, std::move(seg) });
                }
            }
        }
    }

    return result;
}

bool DiamondBoard::has_winning_diamond(char s) const {
    auto lines3 = collect_lines(s, 3);
    auto lines4 = collect_lines(s, 4);

    for (const auto& l3 : lines3) {
        for (const auto& l4 : lines4) {
            if (l3.dir == l4.dir) continue;

            int shared = 0;
            for (const auto& p3 : l3.cells) {
                for (const auto& p4 : l4.cells) {
                    if (p3 == p4) {
                        ++shared;
                    }
                }
            }

            if (shared <= 1) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_diamond_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_diamond(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';
    return n_moves == MAX_DIAMOND_MOVES &&
           !has_winning_diamond(s) &&
           !has_winning_diamond(opp);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(MAX_DIAMOND_MOVES - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_diamond_cell(i, j) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}