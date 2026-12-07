/**
 * @file BaseRenderer.hpp
 * @brief Clasa abstracta de baza pentru afisarea jocului.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

#include "GameEngine.hpp"

/**
 * @brief Interfata pe care trebuie sa o aiba orice desenator.
 *
 * Spune ce trebuie sa stie sa afiseze un desenator, fara sa spuna cum.
 * Permite inlocuirea afisarii in consola cu alta, fara a schimba restul
 * programului. Toate textele afisate jucatorului apartin desenatorului.
 */
class BaseRenderer {
public:
    /**
     * @brief Destructor virtual, pentru stergerea corecta prin pointer la baza.
     */
    virtual ~BaseRenderer() = default;

    /**
     * @brief Afiseaza tabla si starea partidei (rezultat sau jucatorul la mutare).
     * @param game Partida de afisat; este doar citita.
     */
    virtual void draw(const GameEngine& game) const = 0;

    /**
     * @brief Afiseaza meniul de alegere a modului de joc.
     */
    virtual void drawMenu() const = 0;

    /**
     * @brief Afiseaza comenzile disponibile in timpul jocului.
     */
    virtual void drawHelp() const = 0;

    /**
     * @brief Afiseaza mesajul pentru o alegere gresita in meniu.
     */
    virtual void drawInvalidChoice() const = 0;

    /**
     * @brief Afiseaza mesajul pentru o mutare invalida.
     */
    virtual void drawInvalidMove() const = 0;

    /**
     * @brief Afiseaza mesajul pentru o comanda necunoscuta.
     */
    virtual void drawUnknownCommand() const = 0;
};
