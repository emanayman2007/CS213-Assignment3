#include "InfinityTTT.h"
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;

// ==================== InfinityTTTBoard ====================

InfinityTTTBoard::InfinityTTTBoard()
    : Board<char>(3, 3, BLANK) {
}

bool InfinityTTTBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    move_history.push_back({x, y});
    ++n_moves;

    if (n_moves > 6 && !move_history.empty()) {
        auto [old_x, old_y] = move_history.front();
        board[old_x][old_y] = BLANK;
        move_history.pop_front();
    }

    return true;
}

bool InfinityTTTBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    if (!move_history.empty() && move_history.back() == make_pair(x, y)) {
        move_history.pop_back();
    }
    --n_moves;
    
    return true;
}

bool InfinityTTTBoard::is_win(const Player<char>& player) const {
    char w = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == w && board[i][1] == w && board[i][2] == w) ||
            (board[0][i] == w && board[1][i] == w && board[2][i] == w)) {
            return true;
        }
    }

    return (board[0][0] == w && board[1][1] == w && board[2][2] == w) ||
        (board[0][2] == w && board[1][1] == w && board[2][0] == w);
}

bool InfinityTTTBoard::is_draw(const Player<char>& player) const {
    return false;
}

unique_ptr<Board<char>> InfinityTTTBoard::clone() const {
    return make_unique<InfinityTTTBoard>(*this);
}

vector<Move<char>> InfinityTTTBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(9);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


// ==================== InfinityTTTConsoleUI ====================

InfinityTTTConsoleUI::InfinityTTTConsoleUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> InfinityTTTConsoleUI::setup_players() {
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

optional<Move<char>> InfinityTTTConsoleUI::get_human_move(const Player<char>& player) {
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
