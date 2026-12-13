#include "SUS.h"
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;


// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : Board<char>(3, 3, BLANK) {
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    int before = count_sus_sequences();
    board[x][y] = sym;
    ++n_moves;
    int gained = count_sus_sequences() - before;

    if (sym == 'S') {
        s_score += gained;
    } else if (sym == 'U') {
        u_score += gained;
    }

    return true;
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    char removed = board[x][y];
    int before = count_sus_sequences();
    board[x][y] = BLANK;
    --n_moves;
    int lost = before - count_sus_sequences();

    if (removed == 'S') {
        s_score -= lost;
    } else if (removed == 'U') {
        u_score -= lost;
    }

    return true;
}

unique_ptr<Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

int SUSBoard::count_sus_sequences() const {
    int count = 0;
    // rows
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == 'S' && board[i][j + 1] == 'U' && board[i][j + 2] == 'S') {
                ++count;
            }
        }
    }
    // columns
    for (int j = 0; j < columns; ++j) {
        for (int i = 0; i <= rows - 3; ++i) {
            if (board[i][j] == 'S' && board[i + 1][j] == 'U' && board[i + 2][j] == 'S') {
                ++count;
            }
        }
    }
    // diagonals
    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == 'S' && board[i + 1][j + 1] == 'U' && board[i + 2][j + 2] == 'S') {
                ++count;
            }
        }
    }
    // anti-diagonals
    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j + 2] == 'S' && board[i + 1][j + 1] == 'U' && board[i + 2][j] == 'S') {
                ++count;
            }
        }
    }

    return count;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        return s_score > u_score;
    }
    if (player.get_symbol() == 'U') {
        return u_score > s_score;
    }
    return false;
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    (void)player;
    return n_moves == rows * columns && s_score == u_score;
}


// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return Move<char>(x, y, player.get_symbol());
}
