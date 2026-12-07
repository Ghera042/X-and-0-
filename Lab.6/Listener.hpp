/**
 * @file Listener.hpp
 * @brief Ascultatorul: citeste si interpreteaza comenzile utilizatorului.
 *
 * Proiect: X si 0 (Tic-Tac-Toe), lucrare de laborator nr. 6
 * @author Numele Prenumele
 * @date 2026
 */
#pragma once

#include <iosfwd>

/**
 * @brief Citeste comenzi dintr-un flux de intrare.
 *
 * Doar citeste si interpreteaza; nu afiseaza nimic, nici mesaje de eroare.
 * Comenzile se scriu cu litere mici.
 */
class Listener {
public:
    /**
     * @brief Creeaza un ascultator pentru un flux de intrare.
     * @param in Fluxul din care se citeste, de exemplu std::cin.
     */
    explicit Listener(std::istream& in) : in_(in) {}

    /**
     * @brief Citeste alegerea din meniul de la inceput.
     * @return '1' (doi jucatori), '2' (contra calculatorului), 'q' (iesire,
     *         inclusiv la sfarsitul intrarii) sau '?' (alegere necunoscuta).
     */
    char listenMode();

    /**
     * @brief Citeste o comanda din timpul jocului.
     * @param[out] row Randul mutarii, de la 0 la 2 (completat doar pentru 'm').
     * @param[out] col Coloana mutarii, de la 0 la 2 (completat doar pentru 'm').
     * @return 'm' (mutare, de exemplu "2 2"), 'r' (restart), 'q' (iesire,
     *         inclusiv la sfarsitul intrarii) sau '?' (comanda necunoscuta).
     */
    char listen(int& row, int& col);

private:
    std::istream& in_; ///< Fluxul din care se citesc comenzile.
};
