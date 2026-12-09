/**
 * @file test.hpp
 * @brief Mini-cadru de testare si lista testelor proiectului.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

/**
 * @brief Inregistreaza rezultatul unei verificari; la esec afiseaza locul si expresia.
 * @param ok Rezultatul verificarii.
 * @param expression Textul expresiei verificate.
 * @param file Fisierul in care se afla verificarea.
 * @param line Linia verificarii.
 */
void check(bool ok, const char* expression, const char* file, int line);

/**
 * @brief Verifica o conditie si o inregistreaza prin check().
 * @param expr Conditia de verificat.
 */
#define CHECK(expr) check((expr), #expr, __FILE__, __LINE__)

/**
 * @brief Testele clasei GameEngine (tests/test_engine.cpp).
 */
void testEngine();

/**
 * @brief Testele clasei Storage (tests/test_storage.cpp).
 */
void testStorage();
