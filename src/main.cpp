#include <fcntl.h> // open(), O_RDONLY
#include <iostream>
#include <unistd.h> // getpid(), getppid()

#include "../include/bledy.h"
#include "../include/definicje.h"
#include "../include/stan.h"
#include "../include/komunikaty.h"

int main() {
    try {
        // klient chce auto klasy B w punkcie W3 na 5 godzin
        Zgloszenie prosba{};
        prosba.mtype = typ_pracownika(2);
        prosba.rodzaj = RodzajZgloszenia::WYPOZYCZENIE;
        prosba.klient = getpid();
        prosba.id_auta = BRAK_AUTA;
        prosba.zamowienie.klasa = KlasaAuta::B;
        prosba.zamowienie.liczba_osob = 3;
        prosba.zamowienie.godziny = 5;
        prosba.zamowienie.kierowca = Kierowca{30, 24, true, true};

        // pracownik odpowiada: auta nie ma tutaj, ale czeka w W5
        Odpowiedz odpowiedz{};
        odpowiedz.mtype = prosba.klient;
        odpowiedz.wynik = Wynik::INNY_PUNKT;
        odpowiedz.id_auta = 7;
        odpowiedz.punkt = PUNKT_LOTNISKO;

        std::cout << "Prosba: mtype " << prosba.mtype
                  << ", klasa " << opis_klasy(prosba.zamowienie.klasa).nazwa
                  << ", godzin " << prosba.zamowienie.godziny << '\n';
        std::cout << "Odpowiedz: " << nazwa_wyniku(odpowiedz.wynik)
                  << ", auto " << odpowiedz.id_auta
                  << ", punkt " << nazwa_punktu(odpowiedz.punkt) << '\n';
        std::cout << "Adresat odpowiedzi to ja: "
                  << (odpowiedz.mtype == getpid() ? "tak" : "nie") << '\n';

        std::cout << "Tresc zgloszenia: " << rozmiar_tresci<Zgloszenie>() << " B\n";
        std::cout << "Tresc uslugi: " << rozmiar_tresci<Usluga>() << " B\n";
        std::cout << "Tresc odpowiedzi: " << rozmiar_tresci<Odpowiedz>() << " B\n";
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}