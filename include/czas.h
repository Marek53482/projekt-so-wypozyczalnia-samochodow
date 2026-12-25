#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_CZAS_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_CZAS_H

#include <ctime>

/*
 * biezacy moment
 * tylko rosnie (CLOCK_MONOTONIC)
 */
timespec teraz();

/*
 * ile minut minelo od startu
 */
int minuty_symulacji(const timespec& start, int ms_na_godzine);

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_CZAS_H