#include <iostream>
#include <locale>
#include <map>
#include <vector>
#include <string>
#include <sstream>
#include <stdlib.h>

enum game_cycle {
    PLAYING,
    RENDERING
};

class board {
    std::vector<char> chess_board;
    std::map<char, int> column;
    std::map<char, wchar_t> pieces;
    char turn;

    /// Returns true if a char exists in a string.
    /// @param c The char being searched for.
    /// @param s The string being analyzed.
    bool is_in(char c, std::string s) { return s.find(c) != std::string::npos; }

    struct move {
        char piece = 'P';
        int start_pos = -1;
        int start_col = 0;
        int start_row = 0;
        int end_pos = -1;
    };

    /// Retrieves the position of the piece being moved by the player on the board in case it has not been specified.
    /// Returns -1 if the move is invalid, and the selected piece's position otherwise.
    int check_coord(move& movement, int team) {
        char piece = movement.piece;
        int e_coord = movement.end_pos;
        int c_col = movement.start_col;
        int c_row = movement.start_row;

        std::string enemies;
        team > 0 ? enemies = "PNBRQK" : enemies = "pnbrqk";

        std::cout << "scol = " << c_col << ", srow = " << c_row << std::endl;

        switch (piece) {
        case 'P': {
            int prev = e_coord - 8*team;
            int prev2 = e_coord - 16*team;
            team > 0 ? piece = 'p' : piece = 'P';
            std::cout << "casing: prev piece = " << chess_board[prev] << std::endl;

            if (is_in(chess_board[e_coord], enemies) // Checks if the target position is occupied by an enemy
            && (chess_board[prev+1] != chess_board[prev-1]) // And if it is either uncontested diagonally by two pawns...
            || c_col != 0) { // Or if the player has specified the column of the pawn they want to use.
                int prev_row = prev + c_col - prev%8 - 1;
                if (chess_board[prev_row] == piece) 
                    { std::cout << "return 0" << std::endl; return prev_row; }
                else if (chess_board[prev+1] == piece) 
                    { std::cout << "return 1" << std::endl; return prev+1; }
                else if (chess_board[prev-1] == piece) 
                    { std::cout << "return 2" << std::endl; return prev-1; }
                else 
                    { std::cout << "return 3" << std::endl; return -1; }
            }

            else if (chess_board[prev] == piece && chess_board[e_coord] == 'E') 
                { std::cout << "return 4" << std::endl; return prev; }

            else if (chess_board[prev2] == piece 
                 && chess_board[e_coord] == 'E'
                 && prev2*team < (63*team - 31)/2) 
                { std::cout << "return 5" << std::endl; return prev2; }

            else { std::cout << "return 6" << std::endl; return -1; }

            break;}
        
        case 'N': {


            break;}

        default:
            break;
        }
        return -1;
    }

public: 
    board(std::map<char, wchar_t> piece_map) : pieces(piece_map), turn('w') { // Generates a default chess board setup.
        column = { {'a', 1}, {'b', 2}, {'c', 3}, {'d', 4}, {'e', 5}, {'f', 6}, {'g', 7}, {'h', 8} };
        char u_line[8] = {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}; 
        char l_line[8] = {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'};

        for(char P : l_line) { chess_board.push_back(P); }
        for(int i = 0; i < 8; i++) { chess_board.push_back('p'); }
        for(int i = 0; i < 32; i++) { chess_board.push_back('E'); }
        for(int i = 0; i < 8; i++) { chess_board.push_back('P'); }
        for(char P : u_line) { chess_board.push_back(P); }
    }

    void process_move(std::string cmd) {
        std::string ns, cols = "abcdefgh", pcs = "NBRQKP";
        std::stringstream ss(cmd);
        std::vector<char> commands;

        while(ss >> ns) {
            for(auto c : ns) { commands.push_back(c); }
        }

        move moving;
        std::cout << commands.size()-1 << std::endl;
        for(int i = commands.size()-1; i >= 0; i--) {
            char p = ' ', c = commands[i];
            if (i-1 >= 0) { p = commands[i-1]; }

            if(is_in(c, pcs) && moving.piece == 'P') { moving.piece = c; }
            else if (c-'0' < 9 && c-'0' > 0) {
                if(is_in(p, cols) && moving.end_pos == -1) {
                    moving.end_pos = (c-'1')*8 + (p-'a');
                    i--;
                }
                else if (is_in(p, cols) && moving.end_pos != -1 && moving.start_pos == -1) {
                    moving.start_pos = (c-'1')*8 + (p-'a');
                    i--;
                }
                else if (((!is_in(p, cols) && moving.end_pos != -1) || (i-1 == 0)) && moving.start_pos == -1) {
                    moving.start_row = c-'0';
                }
                else {std::cout << "invalid movement!\n"; break;}
            }
            else if (is_in(c, cols) && moving.end_pos != 0 && moving.start_pos == -1) {
                moving.start_col = c-'`';
            }
            else {std::cout << "invalid movement!\n"; break;}
        }

        int s_pos;
        if (moving.start_pos < 0) { s_pos = check_coord(moving, 1); }
        else { s_pos = moving.start_pos; }

        if (s_pos >= 0) {
            std::cout << "s_pos is " << s_pos << std::endl;
            chess_board[moving.end_pos] = chess_board[s_pos];
            chess_board[s_pos] = 'E';
        }

        std::cout << "chosen piece: " << moving.piece << "\nchosen start: " << moving.start_pos << 
                     "\nchosen target: " << moving.end_pos << std::endl;
    }

    void print_board() {
        std::wcout << "   a b c d e f g h\n\n";
        for(int i = 0; i < 8; i++) {
            std::wcout << 8-i << " ";
            for(int j = 9*i; j < 9*(i+1); j++) {
                std::wcout << " " << chess_board[j];
            }
        }
        std::wcout << L'\u000A';
        if (turn == 'w') {std::wcout << "White's turn >> ";}
        else {std::wcout << "Black's turn >> ";}
    }

    void print_board_test() {
        std::cout << "   a b c d e f g h\n\n";
        for(int i = 0; i < 8; i++) {
            std::cout << 8-i << " ";
            for(int j = 64 - 8*(i+1); j <= 63 - 8*i; j++) {
                std::cout << " " << chess_board[j];
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
        if (turn == 'w') {std::cout << "White's turn >> ";}
        else {std::cout << "Black's turn >> ";}
    }
};

int main() {
    setlocale(LC_ALL, "");
    std::map<char, wchar_t> pieces = { {'p', L'\u265F'}, {'n', L'\u265E'}, {'b', L'\u265D'}, {'r', L'\u265C'}, {'q', L'\u265B'}, {'k', L'\u265A'}, {'e', L'\u25A0'},
                                       {'P', L'\u2659'}, {'N', L'\u2658'}, {'B', L'\u2657'}, {'R', L'\u2656'}, {'Q', L'\u2655'}, {'K', L'\u2654'}, {'E', L'\u25A1'} };
    std::string sss;

    board CB(pieces);

    while (true) {
        CB.print_board_test();
        std::getline(std::cin, sss);
        CB.process_move(sss);
    }
    CB.print_board_test();

    return 0;
}