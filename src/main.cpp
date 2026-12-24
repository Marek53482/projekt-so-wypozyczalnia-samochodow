#include <iostream>
#include <cstdlib> // EXIT_FAILURE

#include "../include/bledy.h"
#include "../include/definicje.h"
#include "../include/parametry.h"

int main(int argc, char* argv[]) {
    try {
        const Parametry p = wczytaj_parametry(argc, argv);
        sprawdz_limit_procesow(p.jednoczesnie);

        std::cout << "Klienci: " << p.klienci << ", jednoczesnie: " << p.jednoczesnie << '\n';
        std::cout << "Dzien: " << p.godziny << " h, godzina trwa " << p.ms << " ms\n";
        std::cout << "Limity aut:";
        for (int i = 0; i < LICZBA_KLAS; ++i) {
            std::cout << ' ' << KLASY.at(i).nazwa << '=' << p.limity.at(i);
        }
        std::cout << '\n';
        return 0;
    } catch (const BladDanych& e) {
        std::cerr << "Niepoprawne dane: " << e.what() << '\n';
        wypisz_uzycie();
        return EXIT_FAILURE;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}