#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_DEFINICJE_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_DEFINICJE_H

#include <array>
#include <string>

/*
 * wartosci z tresci
 * numeracja punktow od 0 do 4 odpowioada W1-W5
 * constexpr - stala znana podczas kompilowania
 */
constexpr int LICZBA_PUNKTOW = 5;
constexpr int PUNKT_LOTNISKO = 4; // W5
constexpr int LICZBA_KLAS = 6;
constexpr int MAX_AUT_KLASY_W_PUNKCIE = 5; // losujemy od 0 do 5
constexpr int MAX_AUT = LICZBA_PUNKTOW * LICZBA_KLAS * MAX_AUT_KLASY_W_PUNKCIE;
constexpr int MAX_OSOB_W_GRUPIE = 9;
constexpr int MAX_GODZIN_WYPOZYCZENIA = 24;
constexpr int MAX_GODZIN_REZERWACJI = 23;

/*
 * dane do ftok()
 * z pliku i znaku powstaje klucz IPC
 */
constexpr const char* PLIK_KLUCZA = "wypozyczalnia.key";
constexpr int ZNAK_PAMIECI = 'S';
constexpr int ZNAK_SEMAFOROW = 'M';
constexpr int ZNAK_KOLEJKI_ZGLOSZEN = 'Z';
constexpr int ZNAK_KOLEJKI_USLUG = 'U';
constexpr int ZNAK_KOLEJKI_ODPOWIEDZI = 'O';
constexpr int PRAWA_IPC = 0600; // odczyt i zapis tylko dla wlasciciela

/*
 * logi
 * procesy pisza do fifo
 * logger przepisuje je do pliku
 */
constexpr const char* PLIK_FIFO = "wypozyczalnia.fifo";
constexpr const char* PLIK_LOGU = "wypozyczalnia.log";

/*
 * klasa wyzsza - wieksza wartosc
 */
enum class KlasaAuta : int {A, B, C, D, SUV, VAN};

enum class StanAuta: int {DOSTEPNE, ZAREZERWOWANE, WYPOZYCZONE, SPRZATANE, USZKODZONE};

struct OpisKlasy {
    const char* nazwa;
    int maks_osob;
    int domyslny_limit; // K1-K6 - maksymalna liczba aut danej klasy w calej wypozyczaln
    bool premium; // kierowca musi miec 25 lat
};

/*
 * indeks - wartosc KlasaAuta
 */
inline constexpr std::array<OpisKlasy, LICZBA_KLAS> KLASY = {{
    {"A", 4, 15, false},
    {"B", 5, 15, false},
    {"C", 5, 10, false},
    {"D", 5, 10, true},
    {"SUV", 5, 8, false},
    {"VAN", 9, 4, false}
}};

const OpisKlasy& opis_klasy(KlasaAuta klasa); // zwraca cechy danej klasy

/*
 * nazwy do logow
 */
const char* nazwa_stanu(StanAuta stan);
std::string nazwa_punktu(int punkt);

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_DEFINICJE_H