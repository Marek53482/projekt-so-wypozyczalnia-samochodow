#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_IPC_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_IPC_H

#include <sys/types.h>

#include "stan.h"

/*
 * plik z ktorego ftok() liczy klucze
 * tworzy i usuwa go tylko proces startowy
 */
void utworz_plik_klucza();
void usun_plik_klucza();
key_t klucz(int znak);

/*
 * SEM_STAN pilnuje pamieci dzielonej
 * utworz i usnun - proces startowy
 * otworz - pozostale procesy
 */
int utworz_semafor();
int otworz_semafor();
void usun_semafor(int semid);

class Blokada {
    public:
        explicit Blokada(int semid);
        ~Blokada();
        Blokada(const Blokada &) = delete; // kopia zwolnilaby semafor drugi raz
    private:
        int semid;
};

/*
 * pamiec dzielona ze stanem wypozyczalni
 * utworz i usun - proces startowy
 * dolacz i odlacz - pozostale procesy
 */
int utworz_pamiec();
void usun_pamiec(int shmid);
StanWypozyczalni* dolacz_pamiec();
void odlacz_pamiec(StanWypozyczalni* stan);

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_IPC_H