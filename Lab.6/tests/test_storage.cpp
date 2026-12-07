/**
 * @file test_storage.cpp
 * @brief Testele clasei Storage (rezultatele salvate in SQLite).
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#include <cstdio>
#include <iostream>

#include "../Storage.hpp"
#include "test.hpp"

static const char* const TEST_DB = "test_tictactoe.db";

static bool statsAre(const Stats& stats, int x, int o, int draws) {
    return stats.xWins == x && stats.oWins == o && stats.draws == draws;
}

void testStorage() {
    std::cout << "Storage\n";
    std::remove(TEST_DB);

    {
        Storage storage(TEST_DB);
        CHECK(statsAre(storage.loadStats(), 0, 0, 0));

        storage.saveResult(1, 'X');
        CHECK(statsAre(storage.loadStats(), 1, 0, 0));

        storage.saveResult(2, 'X');
        storage.saveResult(1, '0');
        storage.saveResult(2, ' ');
        storage.saveResult(1, ' ');
        CHECK(statsAre(storage.loadStats(), 2, 1, 2));
    }

    {
        Storage storage(TEST_DB);
        CHECK(statsAre(storage.loadStats(), 2, 1, 2));

        storage.saveResult(2, '0');
        CHECK(statsAre(storage.loadStats(), 2, 2, 2));
    }

    std::remove(TEST_DB);

    {
        Storage storage(TEST_DB);
        CHECK(statsAre(storage.loadStats(), 0, 0, 0));
    }
    std::remove(TEST_DB);

    {
        Storage storage("/nonexistent/folder/test.db");
        storage.saveResult(1, 'X');
        CHECK(statsAre(storage.loadStats(), 0, 0, 0));
    }
}
