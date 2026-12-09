/**
 * @file test_main.cpp
 * @brief Programul de teste: ruleaza toate testele si afiseaza rezultatul.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#include <iostream>

#include "test.hpp"

static int total = 0;
static int failed = 0;

void check(bool ok, const char* expression, const char* file, int line) {
    total++;
    if (!ok) {
        failed++;
        std::cout << "  ESEC " << file << ":" << line << "  " << expression << "\n";
    }
}

int main() {
    testEngine();
    testStorage();

    std::cout << "\n" << total - failed << " din " << total << " verificari trecute\n";
    return failed == 0 ? 0 : 1;
}
