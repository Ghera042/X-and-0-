/**
 * @file Computer.hpp
 * @brief Jucatorul calculator: alege o mutare la intamplare.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

#include "GameEngine.hpp"

/**
 * @brief Calculatorul care joaca X si 0.
 *
 * Nu are nicio strategie: alege o celula libera la intamplare. Nu citeste,
 * nu afiseaza si nu modifica jocul; mutarea alesa o executa apelantul.
 */
class Computer {
public:
    /**
     * @brief Porneste generatorul de numere aleatoare din ora curenta.
     *
     * Doua programe pornite in aceeasi secunda au aceeasi secventa aleatoare.
     */
    Computer();

    /**
     * @brief Alege o celula libera la intamplare.
     * @param game Partida curenta. Trebuie sa nu fie terminata, altfel nu
     *             exista nicio celula libera.
     * @return Mutarea aleasa (jucatorul este cel aflat la rand).
     */
    Move chooseMove(const GameEngine& game) const;
};
