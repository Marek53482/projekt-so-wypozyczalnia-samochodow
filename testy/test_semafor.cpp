#include <fcntl.h>    // open()
#include <iostream>
#include <sys/wait.h> // wait()
#include <unistd.h>   // fork(), pread(), pwrite()

#include "bledy.h"
#include "ipc.h"

constexpr int PROCESY = 4;
constexpr int POWTORZENIA = 10000;

/*
 * odczytuje liczbe z pliku
 * dodaje 1 i zapisuje z powrotem
 */
void zwieksz(int fd) {
    int liczba = 0;
    sprawdz(pread(fd, &liczba, sizeof(liczba), 0), "pread");
    ++liczba;
    sprawdz(pwrite(fd, &liczba, sizeof(liczba), 0), "pwrite");
}

/*
 * kilka procesow naraz zwieksza ten sam licznik
 */
int policz(int semid, bool z_semaforem) {
    const int fd = sprawdz(open("test_licznik.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600), "open");
    int liczba = 0;
    sprawdz(pwrite(fd, &liczba, sizeof(liczba), 0), "pwrite");

    for (int i = 0; i < PROCESY; ++i) {
        if (sprawdz(fork(), "fork") == 0) {
            // tu dziala proces potomny
            for (int j = 0; j < POWTORZENIA; ++j) {
                if (z_semaforem) {
                    Blokada blokada(semid);
                    zwieksz(fd);
                } else {
                    zwieksz(fd);
                }
            }
            _exit(0);
        }
    }
    for (int i = 0; i < PROCESY; ++i) {
        sprawdz(wait(nullptr), "wait");
    }

    sprawdz(pread(fd, &liczba, sizeof(liczba), 0), "pread");
    sprawdz(close(fd), "close");
    sprawdz(unlink("test_licznik.tmp"), "unlink");
    return liczba;
}

int main() {
    try {
        utworz_plik_klucza();
        const int semid = utworz_semafor();

        std::cout << "Powinno byc:  " << PROCESY * POWTORZENIA << std::endl;
        std::cout << "Bez semafora: " << policz(semid, false) << std::endl;
        std::cout << "Z semaforem:  " << policz(semid, true) << std::endl;

        usun_semafor(semid);
        usun_plik_klucza();
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}