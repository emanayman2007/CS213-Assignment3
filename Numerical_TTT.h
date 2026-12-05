#ifndef NUMERICAL_TTT_H
#define NUMERICAL_TTT_H

#include <iostream>
#include <vector>
#include <limits>
#include "BoardGame_Framework.h"

using namespace std;

class NumTTT_Board : public Board<int> {
private:
    bool used[10] = {false};

    bool check_line(int a, int b, int c) const {
        return (a != 0 && b != 0 && c != 0 && (a + b + c == 15));
    }

public:
    NumTTT_Board() : Board<int>(3, 3) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = 0;
            }
        }
    }

    bool update_board(Move<int>* move) override {
        if (move == nullptr) return false;

        int x = move->get_x();
        int y = move->get_y();
        int val = move->get_symbol();

        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != 0) {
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
        n_moves++;
        return true;
    }

    bool is_win(Player<int>* player) override {
        for (int i = 0; i < 3; i++) {
            if (check_line(board[i][0], board[i][1], board[i][2])) return true;
            if (check_line(board[0][i], board[1][i], board[2][i])) return true;
        }
        if (check_line(board[0][0], board[1][1], board[2][2])) return true;
        if (check_line(board[0][2], board[1][1], board[2][0])) return true;

        return false;
    }

    bool is_lose(Player<int>* player) override {
        return false;
    }

    bool is_draw(Player<int>* player) override {
        return (n_moves == 9 && !is_win(player));
    }

    bool game_is_over(Player<int>* player) override {
        return is_win(player) || is_draw(player);
    }

    vector<int> get_available_numbers(bool is_odd) const {
        vector<int> avail;
        for (int num = (is_odd ? 1 : 2); num <= 9; num += 2) {
            if (!used[num]) {
                avail.push_back(num);
            }
        }
        return avail;
    }

    static bool is_odd_symbol(int sym) {
        return (sym % 2 != 0);
    }

    vector<Move<int>*> get_valid_moves(int sym) const {
        vector<Move<int>*> valid;
        if (n_moves >= 9) return valid;

        bool expected_odd = (n_moves % 2 == 0);
        if (is_odd_symbol(sym) != expected_odd) {
            return valid;
        }

        vector<int> avail = get_available_numbers(expected_odd);
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 0) {
                    for (int num : avail) {
                        valid.push_back(new Move<int>(i, j, num));
                    }
                }
            }
        }
        return valid;
    }
};

class NumTTT_UI : public UI<int> {
public:
    NumTTT_UI() : UI<int>("Welcome to Numerical Tic-Tac-Toe", 3) {}

    void display_board_matrix(const vector<vector<int>>& matrix) const override {
        cout << "\n";
        for (int i = 0; i < 3; i++) {
            cout << " | ";
            for (int j = 0; j < 3; j++) {
                if (matrix[i][j] == 0) {
                    cout << ". | ";
                } else {
                    cout << matrix[i][j] << " | ";
                }
            }
            cout << "\n-------------\n";
        }
        cout << "\n";
    }

    Player<int>** setup_players() override {
        Player<int>** players = new Player<int>*[2];
        string name1, name2;

        cout << "Enter Player 1 name (Odd numbers: 1, 3, 5, 7, 9): ";
        cin >> name1;
        players[0] = new Player<int>(name1, 1, PlayerType::HUMAN);

        cout << "Enter Player 2 name (Even numbers: 2, 4, 6, 8): ";
        cin >> name2;
        players[1] = new Player<int>(name2, 2, PlayerType::HUMAN);

        return players;
    }

    Move<int>* get_human_move(Player<int>* player) override {
        int x, y, val;
        bool is_odd = (player->get_symbol() % 2 != 0);

        NumTTT_Board* b = dynamic_cast<NumTTT_Board*>(player->get_board_ptr());
        if (b != nullptr) {
            vector<int> avail = b->get_available_numbers(is_odd);
            cout << player->get_name() << "'s remaining numbers: ";
            for (size_t i = 0; i < avail.size(); i++) {
                cout << avail[i] << (i + 1 < avail.size() ? ", " : "");
            }
            cout << "\n";
        }

        while (true) {
            cout << "Enter row (0-2), column (0-2), and number: ";
            cin >> x >> y >> val;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter numbers only.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        return new Move<int>(x, y, val);
    }
};

#endif
