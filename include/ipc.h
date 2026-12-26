#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_IPC_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_IPC_H

#include <cerrno>
#include <sys/msg.h> // msgsnd() msgrcv()
#include <sys/types.h>

#include "bledy.h"
#include "komunikaty.h"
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

/*
 * kolejki komunikatow
 * znak np. ZNAK_KOLEJKI_USLOG
 * utworz i usun - proces startowy
 * otworz - pozostale procesy
 */
int utworz_kolejke(int znak);
int otworz_kolejke(int znak);
void usun_kolejke(int msqid);

/**/
template <typename T>
void wyslij(int msqid, const T& komunikat) {
    int wynik;
    do {
        wynik = msgsnd(msqid, &komunikat, rozmiar_tresci<T>(), 0);
    } while (wynik == -1 && errno == EINTR);

    sprawdz(wynik, "msgsnd");
}

/*
 * czekan na komunikat o podanym mtype
 * false gdy czekanie zostalo przerwane przez sygnal
 */
template <typename T>
bool odbierz(int msqid, T& komunikat, long mtype) {
    const ssize_t wynik = msgrcv(msqid, &komunikat, rozmiar_tresci<T>(), mtype, 0);

    if (wynik == -1 && errno == EINTR) {
        return false;
    }

    sprawdz(wynik, "msgrcv");
    return true;
}

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_IPC_H