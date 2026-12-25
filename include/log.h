#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_LOG_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_LOG_H

#include <ctime>
#include <string>

void otworz_log(const std::string& nazwa);

void ustaw_zegar_log(const timespec& strt, int ms_na_godzine);

/*
 * [godzina] NAZWA PID: tekst
 */
void zapisz_log(const std::string& tekst);

void zamknij_log();

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_LOG_H