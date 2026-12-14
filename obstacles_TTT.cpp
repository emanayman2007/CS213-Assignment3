#include "Obstacles_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

ObstaclesBoard::ObstaclesBoard()
    : bgf::Board<char>(6, 6, BLANK) {
}

void ObstaclesBoard::add_random_obstacles(int count) {
    std::vector<std::pair<int, int>> empty_cells;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                empty_cells.emplace_back(i, j);
            }
        }
    }

    std::shuffle(empty_cells.begin(), empty_cells.end(), rng);
    int to_add = std::min(count, static_cast<int>(empty_cells.size()));
    for (int k = 0; k < to_add; ++k) {
        board[empty_cells[k].first][empty_cells[k].second] = OBSTACLE;
    }
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    if (n_moves % 2 == 0) {
        add_random_obstacles(2);
    }

    return true;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != s) continue;

            for (const auto& d : dirs) {
                if (!in_bounds(r + 3 * d[0], c + 3 * d[1])) continue;

                bool match = true;
                for (int k = 1; k < 4; ++k) {
                    if (board[r + k * d[0]][c + k * d[1]] != s) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
    }

    return false;
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                return false;
            }
        }
    }
    return true;
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

ObstaclesConsoleUI::ObstaclesConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}