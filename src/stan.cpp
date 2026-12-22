#include "../include/stan.h"

#include <stdexcept>

void ustaw_stan_poczatkowy(StanWypozyczalni& stan) {
    stan = StanWypozyczalni{}; // zeruje wszystkie pola
    stan.punkt_otwarty.fill(true);
    stan.rezerwacje_dzialaja = true;
}

int dodaj_auto(StanWypozyczalni& stan, KlasaAuta klasa, int punkt) {
    if (stan.liczba_aut >= MAX_AUT) {
        throw std::length_error("dodaj_auto: brak miejsca na kolejne auto");
    }

    const int id = stan.liczba_aut;
    stan.auta.at(id) = Auto{id, klasa, StanAuta::DOSTEPNE, punkt, BRAK_PROCESU};
    ++stan.liczba_aut;
    return id;
}

int policz_dostepne(const StanWypozyczalni& stan, KlasaAuta klasa, int punkt) {
    int ile = 0;
    for (int i = 0; i < stan.liczba_aut; ++i) {
        const Auto& a = stan.auta.at(i);
        if (a.stan == StanAuta::DOSTEPNE && a.klasa == klasa && a.punkt == punkt) {
            ++ile;
        }
    }
    return ile;
}