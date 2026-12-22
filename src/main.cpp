#include <fcntl.h>    // open(), O_RDONLY
#include <iostream>   // std::cout
#include <unistd.h>   // getpid(), getppid()

#include "../include/bledy.h"
#include "../include/definicje.h"

int main() {
    try {
        std::cout << "Maks. liczba aut: " << MAX_AUT << '\n';

        for (const OpisKlasy& klasa : KLASY) {
            std::cout << "Klasa " << klasa.nazwa
                      << ": osob " << klasa.maks_osob
                      << ", limit " << klasa.domyslny_limit
                      << (klasa.premium ? ", premium" : "") << '\n';
        }

        for (int punkt = 0; punkt < LICZBA_PUNKTOW; ++punkt) {
            std::cout << nazwa_punktu(punkt) << ' ';
        }
        std::cout << '\n';

        std::cout << "Klasa D: " << opis_klasy(KlasaAuta::D).nazwa
                  << ", stan: " << nazwa_stanu(StanAuta::DOSTEPNE) << '\n';
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}