#include "../include/ipc.h"

#include <cerrno>
#include <cstdio> // std::perror
#include <fcntl.h> // creat()
#include <mutex>
#include <sys/ipc.h> // ftok()
#include <sys/sem.h> // semget() semctl() semop()
#include <sys/shm.h> // shmget() shmat() shmdt() shmctl()
#include <unistd.h> // close() unlink()

#include "../include/bledy.h"
#include "../include/definicje.h"

/*
 * arg semctl()
 * system wymaga zeby program sam go zdefiniowal
 */
union semun {
    int val;
    semid_ds* buf;
};

void utworz_plik_klucza() {
    const int fd = sprawdz(creat(PLIK_KLUCZA, PRAWA_IPC), "creat klucz");
    sprawdz(close(fd), "close klucz");
}

void usun_plik_klucza() {
    sprawdz(unlink(PLIK_KLUCZA), "unlink klucz");
}

key_t klucz(int znak) {
    return sprawdz(ftok(PLIK_KLUCZA, znak), "ftok");
}

int utworz_semafor() {
    const int semid = sprawdz(semget(klucz(ZNAK_SEMAFOROW), 1, IPC_CREAT | IPC_EXCL | PRAWA_IPC), "semget");
    semun poczatek{};
    poczatek.val = 1; // 1 = wolny
    sprawdz(semctl(semid, 0, SETVAL, poczatek), "semctl SETVAL");

    return semid;
}

int otworz_semafor() {
    return sprawdz(semget(klucz(ZNAK_SEMAFOROW), 1, 0), "semget");
}

void usun_semafor(int semid) {
    sprawdz(semctl(semid, 0, IPC_RMID), "semctl IPC_RMID");
}

Blokada::Blokada(int semid) : semid(semid) {
    sembuf p{0, -1, SEM_UNDO};
    int wynik;
    do {
        wynik = semop(semid, &p, 1);
    } while (wynik == -1 && errno == EINTR);

    sprawdz(wynik, "semop P");
}

Blokada::~Blokada() {
    sembuf v{0, 1, SEM_UNDO};
    if (semop(semid, &v, 1) == -1) {
        std::perror("semop V");
    }
}

int utworz_pamiec() {
    return sprawdz(shmget(klucz(ZNAK_PAMIECI), sizeof(StanWypozyczalni), IPC_CREAT | IPC_EXCL | PRAWA_IPC), "shmget");
}

void usun_pamiec(int shmid) {
    sprawdz(shmctl(shmid, IPC_RMID, nullptr), "shmctl IPC_RMID");
}

StanWypozyczalni* dolacz_pamiec() {
    const int shmid = sprawdz(shmget(klucz(ZNAK_PAMIECI), sizeof(StanWypozyczalni), 0), "shmget");
    void* adres = shmat(shmid, nullptr, 0);

    if (adres == reinterpret_cast<void*>(-1)) { // shmat zwraca adres
        zglos_blad("shmat");
    }

    return static_cast< StanWypozyczalni* >(adres);
}

void odlacz_pamiec(StanWypozyczalni* stan) {
    sprawdz(shmdt(stan), "shmdt");
}

int utworz_kolejke(int znak) {
    return sprawdz(msgget(klucz(znak), IPC_CREAT | IPC_EXCL | PRAWA_IPC), "msgget");
}

int otworz_kolejke(int znak) {
    return sprawdz(msgget(klucz(znak), 0), "msgget");
}

void usun_kolejke(int msqid) {
    sprawdz(msgctl(msqid, IPC_RMID, nullptr), "msgctl IPC_RMID");
}