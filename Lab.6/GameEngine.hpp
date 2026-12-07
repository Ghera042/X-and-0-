/**
 * @file GameEngine.hpp
 * @brief Motorul jocului X si 0: tabla, regulile si istoricul mutarilor.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

#include <array>
#include <vector>

/**
 * @brief O mutare facuta de un jucator.
 */
struct Move {
    char player; ///< Jucatorul care a mutat: 'X' sau '0' (zero).
    int row;     ///< Randul celulei, de la 0 la 2.
    int col;     ///< Coloana celulei, de la 0 la 2.
};

/**
 * @brief Compara doua mutari dupa pozitia pe tabla, rand cu rand.
 *
 * Folosita de std::sort pentru a afisa mutarile in ordinea pozitiilor.
 *
 * @param a Prima mutare.
 * @param b A doua mutare.
 * @return true daca celula lui @p a este inaintea celulei lui @p b.
 */
inline bool operator<(const Move& a, const Move& b) {
    return a.row * 3 + a.col < b.row * 3 + b.col;
}

/**
 * @brief Starea si regulile unei partide de X si 0.
 *
 * Clasa tine minte tabla 3x3, jucatorul curent, castigatorul si istoricul
 * mutarilor. Nu afiseaza nimic, nu citeste de la tastatura, nu alege mutari
 * si nu salveaza nimic pe disc. O celula libera contine ' ' (spatiu), iar
 * jucatorii sunt 'X' si '0' (zero). X muta primul.
 */
class GameEngine {
public:
    std::array<std::array<char, 3>, 3> board; ///< Tabla: board[rand][coloana]; ' ' inseamna celula libera.
    char current;                             ///< Jucatorul la mutare: 'X' sau '0'.
    char winner;                              ///< ' ' cat timp nu exista castigator, altfel 'X' sau '0'.
    std::vector<Move> history;                ///< Mutarile facute, in ordinea jocului.

    /**
     * @brief Creeaza o partida noua (apeleaza reset()).
     */
    GameEngine() { reset(); }

    /**
     * @brief Porneste o partida noua.
     *
     * Goleste tabla, sterge istoricul, da mutarea lui X si anuleaza castigatorul.
     */
    void reset();

    /**
     * @brief Incearca sa faca mutarea jucatorului curent.
     *
     * Daca mutarea este valida, pune simbolul pe tabla, o adauga in istoric,
     * apoi fie declara castigatorul, fie da mutarea celuilalt jucator.
     *
     * @param row Randul celulei, de la 0 la 2.
     * @param col Coloana celulei, de la 0 la 2.
     * @return true daca mutarea a fost facuta. false daca partida s-a
     *         terminat, coordonatele sunt in afara tablei sau celula este ocupata
     *         (in aceste cazuri starea jocului nu se schimba).
     */
    bool makeMove(int row, int col);

    /**
     * @brief Spune daca partida s-a terminat.
     * @return true daca exista un castigator sau tabla este plina (egalitate).
     */
    bool isFinished() const;

    /**
     * @brief Da mutarile unui jucator, sortate dupa pozitia pe tabla.
     * @param player Jucatorul cautat: 'X' sau '0'.
     * @return Mutarile lui @p player, in ordinea pozitiilor (nu a jocului).
     */
    std::vector<Move> movesOf(char player) const;

    /**
     * @brief Compara doua partide.
     * @param other Partida cu care se compara.
     * @return true daca tabla, jucatorul curent si castigatorul sunt identice
     *         (istoricul nu se compara).
     */
    bool operator==(const GameEngine& other) const;

    /**
     * @brief Opusul lui operator==.
     * @param other Partida cu care se compara.
     * @return true daca partidele difera.
     */
    bool operator!=(const GameEngine& other) const { return !(*this == other); }

private:
    /**
     * @brief Verifica daca un jucator are 3 simboluri in linie.
     * @param player Jucatorul verificat: 'X' sau '0'.
     * @return true daca are un rand, o coloana sau o diagonala completa.
     */
    bool isWinning(char player) const;
};
