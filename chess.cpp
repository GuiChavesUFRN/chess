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

    struct move {
        char piece = 'p';
        int start_pos = 0;
        int end_pos = 0;
    };

public: 
    board(std::map<char, wchar_t> piece_map) : pieces(piece_map), turn('w') {
        column = { {'a', 1}, {'b', 2}, {'c', 3}, {'d', 4}, {'e', 5}, {'f', 6}, {'g', 7}, {'h', 8} };
        char u_line[8] = {'R', 'B', 'N', 'Q', 'K', 'N', 'B', 'R'};
        char l_line[8] = {'r', 'b', 'n', 'q', 'k', 'n', 'b', 'r'};

        for(char P : u_line) {chess_board.push_back(P);}
        for(int i = 0; i < 8; i++) {chess_board.push_back('P');}
        for(int i = 0; i < 32; i++) {
            chess_board.push_back('E');
        }
        for(int i = 0; i < 8; i++) {chess_board.push_back('p');}
        for(char P : l_line) {chess_board.push_back(P);}
    }

    void process_move(std::string cmd) {
        std::string ns, cols = "abcdefgh", pcs = "NBRQK";
        std::stringstream ss(cmd);
        std::vector<char> commands;

        while(ss >> ns) {
            for(auto c : ns) { commands.push_back(c); }
        }

        move moving;
        for(int i = 0; i < commands.size(); i++) {
            char c = commands[i];

            if(pcs.find(c) && moving.piece == 'p') { moving.piece = c; }
            else if(cols.find(c)) {
                if(i+1 < commands.size() && commands[i+1]-'0' < 9 && commands[i+1]-'0' > 0) {
                    
                }
            }
        }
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
            for(int j = 8*i; j < 8*(i+1); j++) {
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