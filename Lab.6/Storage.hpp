/**
 * @file Storage.hpp
 * @brief Salvarea rezultatelor partidelor intr-o baza de date SQLite.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

#include <memory>
#include <string>

struct sqlite3;

/**
 * @brief Numarul de partide terminate, pe rezultate.
 */
struct Stats {
    int xWins; ///< Cate partide a castigat X.
    int oWins; ///< Cate partide a castigat 0.
    int draws; ///< Cate partide s-au terminat la egalitate.
};

/**
 * @brief Baza de date cu rezultatele partidelor.
 *
 * Datele se pastreaza intr-un fisier SQLite, deci raman si dupa inchiderea
 * programului. Biblioteca externa SQLite este folosita doar in Storage.cpp.
 * Daca fisierul nu poate fi deschis, programul nu se opreste: rezultatele
 * nu se salveaza, iar statistica ramane 0.
 */
class Storage {
public:
    /**
     * @brief Deschide baza de date sau o creeaza, daca nu exista.
     * @param file Calea fisierului bazei de date, de exemplu "tictactoe.db".
     */
    explicit Storage(const std::string& file);

    /**
     * @brief Adauga in baza rezultatul unei partide terminate.
     * @param mode Modul de joc: 1 = doi jucatori, 2 = contra calculatorului.
     * @param winner 'X' sau '0' pentru castigator, ' ' pentru egalitate.
     */
    void saveResult(int mode, char winner);

    /**
     * @brief Numara partidele salvate, pe rezultate.
     * @return Victoriile lui X, victoriile lui 0 si egalitatile, din toate
     *         rularile programului care au folosit acelasi fisier.
     */
    Stats loadStats() const;

private:
    std::unique_ptr<sqlite3, int (*)(sqlite3*)> db_; ///< Conexiunea la baza de date; se inchide automat.
};
