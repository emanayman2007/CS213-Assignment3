#include "FourInARow.h"
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : Board<char>(6, 7, BLANK) {
}

int FourInARowBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) {
        return -1;
    }
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInARowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    int row = lowest_empty_row(col);
    if (row == -1) {
        return false;
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) {
        return false;
    }

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    // Horizontal
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == s && board[r][c + 1] == s &&
                board[r][c + 2] == s && board[r][c + 3] == s) {
                return true;
            }
        }
    }

    // Vertical
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == s && board[r + 1][c] == s &&
                board[r + 2][c] == s && board[r + 3][c] == s) {
                return true;
            }
        }
    }

    // Diagonal down right
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == s && board[r + 1][c + 1] == s &&
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) {
                return true;
            }
        }
    }

    // Diagonal up right
    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == s && board[r - 1][c + 1] == s &&
                board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

unique_ptr<Board<char>> FourInARowBoard::clone() const {
    return make_unique<FourInARowBoard>(*this);
}

vector<Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(columns);

    for (int col = 0; col < columns; ++col) {
        int row = lowest_empty_row(col);
        if (row != -1) {
            moves.emplace_back(row, col, symbol);
        }
    }
    return moves;
}


// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : ConsoleUI<char>(6) {
}

array<shared_ptr<Player<char>>, 2> FourInARowConsoleUI::setup_players() {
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> FourInARowConsoleUI::get_human_move(const Player<char>& player) {
    int col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";

    while (!(cin >> col) || col < 0 || col > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a column number between 0 and 6: ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return Move<char>(0, col, player.get_symbol());
}
