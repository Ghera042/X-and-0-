/**
 * @file Renderer.hpp
 * @brief Desenatorul care afiseaza jocul intr-un flux de iesire.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

#include <iosfwd>

#include "BaseRenderer.hpp"

/**
 * @brief Implementarea in consola a lui BaseRenderer.
 *
 * Scrie intr-un std::ostream tot ce vede jucatorul. Nu citeste nimic si nu
 * modifica jocul (primeste partida doar pentru citire).
 */
class Renderer : public BaseRenderer {
public:
    /**
     * @brief Creeaza un desenator pentru un flux de iesire.
     * @param out Fluxul in care se scrie, de exemplu std::cout.
     */
    explicit Renderer(std::ostream& out) : out_(out) {}

    /**
     * @brief Deseneaza tabla cu coordonate de la 1 la 3, apoi starea partidei.
     * @param game Partida de afisat.
     */
    void draw(const GameEngine& game) const override;

    /**
     * @brief Afiseaza meniul cu cele doua moduri de joc si iesirea.
     */
    void drawMenu() const override;

    /**
     * @brief Afiseaza comenzile de restart si iesire.
     */
    void drawHelp() const override;

    /**
     * @brief Afiseaza mesajul pentru o alegere gresita in meniu.
     */
    void drawInvalidChoice() const override;

    /**
     * @brief Afiseaza mesajul pentru o mutare invalida.
     */
    void drawInvalidMove() const override;

    /**
     * @brief Afiseaza mesajul pentru o comanda necunoscuta.
     */
    void drawUnknownCommand() const override;

private:
    std::ostream& out_; ///< Fluxul in care se scrie.
};
