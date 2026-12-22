#include <fcntl.h>    // open(), O_RDONLY
#include <iostream>   // std::cout
#include <unistd.h>   // getpid(), getppid()

#include "../include/bledy.h"
#include "../include/definicje.h"
#include "../include/stan.h"

int main() {
    try {
        StanWypozyczalni stan;
        ustaw_stan_poczatkowy(stan);

        dodaj_auto(stan, KlasaAuta::B, 0);
        dodaj_auto(stan, KlasaAuta::B, 0);
        const int id = dodaj_auto(stan, KlasaAuta::VAN, PUNKT_LOTNISKO);

        std::cout << "Rozmiar stanu: " << sizeof(StanWypozyczalni) << " B\n";
        std::cout << "Aut we flocie: " << stan.liczba_aut << '\n';
        std::cout << "Klasa B w W1: " << policz_dostepne(stan, KlasaAuta::B, 0) << '\n';

        // ktos wypozycza vana
        stan.auta.at(id).stan = StanAuta::WYPOZYCZONE;
        stan.auta.at(id).punkt = BRAK_PUNKTU;

        std::cout << "Auto " << id << " (" << opis_klasy(stan.auta.at(id).klasa).nazwa
                  << "): " << nazwa_stanu(stan.auta.at(id).stan) << '\n';
        std::cout << "VAN w " << nazwa_punktu(PUNKT_LOTNISKO) << ": "
                  << policz_dostepne(stan, KlasaAuta::VAN, PUNKT_LOTNISKO) << '\n';
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}