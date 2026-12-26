#include <iostream>
#include <sys/wait.h> // wait()
#include <unistd.h> // fork() getpid()

#include "bledy.h"
#include "ipc.h"

constexpr int KLIENCI = 5;

/*
 * pracownik W1 odbiera zgloszenie
 * odsyla odpowiedz temu, kto pytal
 */
void pracownik() {
    const int zgloszenia = otworz_kolejke(ZNAK_KOLEJKI_ZGLOSZEN);
    const int odpowiedzi = otworz_kolejke(ZNAK_KOLEJKI_ODPOWIEDZI);

    for (int i = 0; i < KLIENCI; ++i) {
        Zgloszenie z{};
        odbierz(zgloszenia, z, typ_pracownika(0));

        Odpowiedz o{};
        o.mtype = z.klient;
        o.wynik = Wynik::OK;
        o.id_auta = z.id_auta;
        wyslij(odpowiedzi, o);
    }
}

/*
 * klient pyta o auto o swoim numerze
 * czeka na odpowiedz dla siebie
 */
void klient(int numer) {
    const int zgloszenia = otworz_kolejke(ZNAK_KOLEJKI_ZGLOSZEN);
    const int odpowiedzi = otworz_kolejke(ZNAK_KOLEJKI_ODPOWIEDZI);

    Zgloszenie z{};
    z.mtype = typ_pracownika(0);
    z.rodzaj = RodzajZgloszenia::WYPOZYCZENIE;
    z.klient = getpid();
    z.id_auta = numer;
    wyslij(zgloszenia, z);

    Odpowiedz o{};
    odbierz(odpowiedzi, o, getpid());
    std::cout << "Klient " << numer << ": " << nazwa_wyniku(o.wynik)
              << ", auto " << o.id_auta << std::endl;
}

int main() {
    try {
        utworz_plik_klucza();
        const int zgloszenia = utworz_kolejke(ZNAK_KOLEJKI_ZGLOSZEN);
        const int odpowiedzi = utworz_kolejke(ZNAK_KOLEJKI_ODPOWIEDZI);

        if (sprawdz(fork(), "fork") == 0) {
            pracownik();
            _exit(0);
        }
        for (int i = 0; i < KLIENCI; ++i) {
            if (sprawdz(fork(), "fork") == 0) {
                klient(i);
                _exit(0);
            }
        }
        for (int i = 0; i < KLIENCI + 1; ++i) {
            sprawdz(wait(nullptr), "wait");
        }

        usun_kolejke(zgloszenia);
        usun_kolejke(odpowiedzi);
        usun_plik_klucza();
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}