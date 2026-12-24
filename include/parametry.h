#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_PARAMETRY_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_PARAMETRY_H

#include <array>

#include "definicje.h"

constexpr int STALE_PROCESY = 11 + LICZBA_PUNKTOW;
constexpr int ZAPAS_PROCESOW = 20; // na programy uruchomione w trakcie symulacji

/*
 * ustawienia symulacji
 * wartosci domyslne jesli uzytkownik czegos nie poda
 */
struct Parametry {
    int klienci = 100; // ilu klientow przyjdzie w ciagu dnia
    int jednoczesnie = 50; // ile klientow moze dzialac jednoczesnie
    int godziny = 24; // dlugosc dnia
    int ms = 500; // ile ms trwa godzina symulacji
    std::array<int, LICZBA_KLAS> limity{}; // K1-K6
};

/*
 * czyta parametry jako nazwa=wartosc
 * rzuca BladDanych jesli cos jest zle podane
 */
Parametry wczytaj_parametry(int argc, char* argv[]);

/*
 * sprawdza czy system pozwoli uruchomic tyle procesow
 * rzuca BladDanych jesli jest ich za duzo
 */
void sprawdz_limit_procesow(int jednoczesnie);

void wypisz_uzycie();

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_PARAMETRY_H