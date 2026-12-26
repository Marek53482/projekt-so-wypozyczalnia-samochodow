#include <iostream>
#include <sys/wait.h> // wait()
#include <unistd.h>   // fork() getpid()

#include "bledy.h"
#include "ipc.h"

constexpr int KLIENCI = 5;

/*
 * jeden klient probuje wziac jedyne auto
 */
void sprobuj_wziac_auto() {
    StanWypozyczalni* stan = dolacz_pamiec();
    const int semid = otworz_semafor();
    {
        Blokada blokada(semid);
        Auto& a = stan->auta.at(0);
        if (a.stan == StanAuta::DOSTEPNE) {
            a.stan = StanAuta::WYPOZYCZONE;
            a.klient = getpid();
            std::cout << "Klient " << getpid() << ": mam auto" << std::endl;
        } else {
            std::cout << "Klient " << getpid() << ": auto ma juz " << a.klient << std::endl;
        }
    }
    odlacz_pamiec(stan);
}

int main() {
    try {
        utworz_plik_klucza();
        const int semid = utworz_semafor();
        const int shmid = utworz_pamiec();

        StanWypozyczalni* stan = dolacz_pamiec();
        ustaw_stan_poczatkowy(*stan);
        dodaj_auto(*stan, KlasaAuta::VAN, 0);

        for (int i = 0; i < KLIENCI; ++i) {
            if (sprawdz(fork(), "fork") == 0) {
                sprobuj_wziac_auto();
                _exit(0);
            }
        }
        for (int i = 0; i < KLIENCI; ++i) {
            sprawdz(wait(nullptr), "wait");
        }

        std::cout << "Na koniec auto jest " << nazwa_stanu(stan->auta.at(0).stan)
                  << ", klient " << stan->auta.at(0).klient << std::endl;

        odlacz_pamiec(stan);
        usun_pamiec(shmid);
        usun_semafor(semid);
        usun_plik_klucza();
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}