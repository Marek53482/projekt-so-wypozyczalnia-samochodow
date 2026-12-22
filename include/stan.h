#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_STAN_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_STAN_H

#include <array>
#include <ctime>
#include <sys/types.h> // pid_t
#include <type_traits> // std::is_trivially_copyable_v

#include "definicje.h"

constexpr int BRAK_PUNKTU = -1; // auto w trasie, nie stoi w zadnym punkcie
constexpr pid_t BRAK_PROCESU = 0;

struct Auto {
    int id;
    KlasaAuta klasa;
    StanAuta stan;
    int punkt; // 0-4 albo BRAK_PUNKTU
    pid_t klient; // kto zarezerwowal lub wypozyczyl, BRAK_PROCESU - nikt
};

/*
 * zawartosc pamieci dzielonej
 * kazdy odczyt i zapis tylko po zajeciu semafora SEM_STAN
 */
struct StanWypozyczalni {
    // czas symulacji
    timespec start;
    int ms_na_godzine;

    std::array<bool, LICZBA_PUNKTOW> punkt_otwarty; // sygnal 1
    bool rezerwacje_dzialaja; // sygnal 2
    bool zwrot_wszystkich; // sygnal 3

    // odbiorcy sygnalow
    std::array<pid_t, LICZBA_PUNKTOW> pid_pracownika;
    pid_t pid_rezerwacji;
    pid_t grupa_klientow;

    // flota
    int liczba_aut;
    std::array<Auto, MAX_AUT> auta;
};

static_assert(std::is_trivially_copyable_v<StanWypozyczalni>, "StanWypozyczalni musi skladac sie z samych prostych danych");

/*
 * stan na poczatek dnia
 * - punkty otwarte
 * - rezerwacje dzialaja
 * - brak aut
 */
void ustaw_stan_poczatkowy(StanWypozyczalni& stan);

/*
 * dopisuje dostepne auto do floty
 * zwraca jego id
 */
int dodaj_auto(StanWypozyczalni& stan, KlasaAuta klasa, int punkt);

/*
 * liczy auta danej klasy dostepne w danym punkcie
 */
int policz_dostepne(const StanWypozyczalni& stan, KlasaAuta klasa, int punkt);

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_STAN_H