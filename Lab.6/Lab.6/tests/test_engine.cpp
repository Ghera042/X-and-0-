/**
 * @file test_engine.cpp
 * @brief Testele clasei GameEngine (starea si regulile jocului).
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#include <iostream>
#include <string>

#include "../GameEngine.hpp"
#include "test.hpp"

// Joaca mutari scrise ca "rand coloana" pe cifre, de la 0, separate prin spatiu: "00 11 02".
static void play(GameEngine& game, const std::string& moves) {
    for (std::size_t i = 0; i + 1 < moves.size(); i += 3)
        game.makeMove(moves[i] - '0', moves[i + 1] - '0');
}

static bool boardIsEmpty(const GameEngine& game) {
    for (const auto& row : game.board)
        for (char cell : row)
            if (cell != ' ') return false;
    return true;
}

static void checkWin(const std::string& moves, char expectedWinner) {
    GameEngine game;
    play(game, moves);
    CHECK(game.winner == expectedWinner);
    CHECK(game.isFinished());
    CHECK(game.current == expectedWinner);

    std::size_t movesBefore = game.history.size();
    bool accepted = false;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (game.board[r][c] == ' ' && game.makeMove(r, c)) accepted = true;
    CHECK(!accepted);
    CHECK(game.history.size() == movesBefore);
}

void testEngine() {
    std::cout << "GameEngine\n";

    {
        GameEngine game;
        CHECK(boardIsEmpty(game));
        CHECK(game.current == 'X');
        CHECK(game.winner == ' ');
        CHECK(!game.isFinished());
        CHECK(game.history.empty());
    }

    {
        GameEngine game;
        CHECK(game.makeMove(1, 1));
        CHECK(game.board[1][1] == 'X');
        CHECK(game.current == '0');
        CHECK(game.history.size() == 1);
        CHECK(game.history[0].player == 'X');
        CHECK(game.history[0].row == 1);
        CHECK(game.history[0].col == 1);

        CHECK(game.makeMove(0, 0));
        CHECK(game.board[0][0] == '0');
        CHECK(game.current == 'X');
    }

    {
        GameEngine game;
        game.makeMove(1, 1);
        CHECK(!game.makeMove(1, 1));
        CHECK(game.current == '0');
        CHECK(game.history.size() == 1);

        CHECK(!game.makeMove(-1, 0));
        CHECK(!game.makeMove(0, -1));
        CHECK(!game.makeMove(3, 0));
        CHECK(!game.makeMove(0, 3));
        CHECK(game.history.size() == 1);
        CHECK(game.current == '0');
    }

    checkWin("00 10 01 11 02", 'X');
    checkWin("10 00 11 01 12", 'X');
    checkWin("20 00 21 01 22", 'X');
    checkWin("00 01 10 02 20", 'X');
    checkWin("01 00 11 02 21", 'X');
    checkWin("02 00 12 01 22", 'X');
    checkWin("00 01 11 02 22", 'X');
    checkWin("02 00 11 01 20", 'X');
    checkWin("00 10 01 11 22 12", '0');

    {
        GameEngine game;
        play(game, "00 01 02 11 10 12 21 20 22");
        CHECK(game.winner == ' ');
        CHECK(game.isFinished());
        CHECK(game.history.size() == 9);
        CHECK(!game.makeMove(0, 0));
    }

    {
        GameEngine game;
        play(game, "00 10 01 11 02");
        game.reset();
        CHECK(boardIsEmpty(game));
        CHECK(game.current == 'X');
        CHECK(game.winner == ' ');
        CHECK(!game.isFinished());
        CHECK(game.history.empty());
        CHECK(game.makeMove(0, 0));
    }

    {
        GameEngine a;
        GameEngine b;
        CHECK(a == b);
        CHECK(!(a != b));

        a.makeMove(0, 0);
        CHECK(a != b);
        CHECK(!(a == b));

        GameEngine copy(a);
        CHECK(copy == a);

        GameEngine assigned;
        assigned = a;
        CHECK(assigned == a);
        CHECK(assigned.board[0][0] == 'X');
        CHECK(assigned.history.size() == 1);

        copy.makeMove(1, 1);
        CHECK(copy != a);
        CHECK(a.history.size() == 1);
    }

    {
        GameEngine a;
        GameEngine b;
        play(a, "00 11");
        play(b, "01 11");
        CHECK(a.current == b.current);
        CHECK(a.winner == b.winner);
        CHECK(a != b);
        CHECK(!(a == b));
    }

    {
        GameEngine a;
        GameEngine b;
        play(a, "00 11 22");
        play(b, "22 11 00");
        CHECK(a.history[0].row != b.history[0].row);
        CHECK(a == b);
    }

    {
        GameEngine game;
        play(game, "22 02 00 01 11");
        std::vector<Move> x = game.movesOf('X');
        std::vector<Move> o = game.movesOf('0');
        CHECK(x.size() == 3);
        CHECK(x[0].row == 0 && x[0].col == 0);
        CHECK(x[1].row == 1 && x[1].col == 1);
        CHECK(x[2].row == 2 && x[2].col == 2);
        CHECK(o.size() == 2);
        CHECK(o[0].row == 0 && o[0].col == 1);
        CHECK(o[1].row == 0 && o[1].col == 2);
        CHECK(game.movesOf('?').empty());
    }

    {
        Move first{'X', 0, 2};
        Move second{'X', 1, 0};
        Move third{'0', 1, 1};
        CHECK(first < second);
        CHECK(second < third);
        CHECK(!(second < first));
        CHECK(!(third < third));
    }
}
