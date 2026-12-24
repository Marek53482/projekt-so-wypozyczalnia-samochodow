#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_KOMUNIKATY_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_KOMUNIKATY_H

#include <cstddef> // std::size_t
#include <sys/types.h> // pid_t
#include <type_traits> // std::is_trivially_copyable_v

#include "definicje.h"

constexpr int BRAK_AUTA = -1;

/*
 * adresaci w kolejce uslug (pole mtype)
 * w kolejce zgloszen mtype to nymer punktu 1-5
 */
constexpr int TYP_REZERWACJA = 6;
constexpr int TYP_KASA = 7;

/*
 * dane kierowcy
 * sprawdzane przez pracownika
 */
struct Kierowca {
    int wiek;
    int staz_miesiecy; // ile ma prawo jazdy
    bool dokumenty_wazne;
    bool karta_kredytowa;
};

/*
 * co chce klient
 * bez zmian przez cala wizyte
 */
struct Zamowienie {
    KlasaAuta klasa;
    int liczba_osob;
    int godziny;
    Kierowca kierowca;
    bool pelne_ubezpieczenie;
    bool dodatkowy_kierowca;
};

/*
 * stan auta przy zwroce
 */
struct StanZwrotu {
    int przejechane_km;
    bool pelny_bak;
    bool uszkodzone;
};

/*
 * kolejka zgloszen
 * klient -> pracownik
 */
enum class RodzajZgloszenia : int {
    WYPOZYCZENIE,
    ZWROT
};

struct Zgloszenie {
    long mtype; // adresat
    RodzajZgloszenia rodzaj;
    pid_t klient; // komu odpowiedziec
    int id_auta; // auto z rezerwacji albo zwracane, ew. BRAK_AUTA
    Zamowienie zamowienie;
    StanZwrotu zwrot;
};

/*
 * kolejka uslug
 * klient lub pracownik -> rezerwacja lub kasa
 */
enum class RodzajUslugi : int {
    ZAREZERWUJ, // rezerwacaj - klient rezerwuje przez przyjsciem
    ANULUJ_REZERWACJE, // rezerwacja - anulowanie rezerwacji
    ZNAJDZ_INNY_PUNKT, // rezerwacja - pracownik nie ma auta u siebie
    WSKAZ_PUNKT_ZWROTU, // rezerwacja - punkt klienta jest zamkniety
    ZABLOKUJ_KAUCJE, // kasa - przy wydaniu auta
    ROZLICZ_ZWROT // kasa - przy zwrocie auta
};

struct Usluga {
    long mtype;
    RodzajUslugi rodzaj;
    pid_t nadawca; // komu odpowiedziec
    pid_t klient; // ktorego klienta dotyczy sprawa
    int punkt; // 0-4
    int id_auta;
    Zamowienie zamowienie;
    StanZwrotu zwrot; // wypelnione tylko przy ROZLICZ_ZWROT
};

/*
 * kolejka odpowiedzi
 * wynik dla tego kto pytal
 * mtype = pid pytajacego
 */
enum class Wynik : int {
    OK,
    KIEROWCA_ODRZUCONY,
    BRAK_AUT,
    INNY_PUNKT, // auto czeka w innym punkcie (pole punkt)
    PUNKT_ZAMKNIETY,
    REZERWACJE_WYLACZONE
};

struct Odpowiedz {
    long mtype;
    Wynik wynik;
    int id_auta;
    int punkt;
    int kwota; // zl
};

/*
 * sprawdzane przy kompilacji: czy komunikat mozna skopiowac bajt po bajcie
 * kolejka kopiuje tylko to, co lezy w strukturze, wiec musza tam byc same wartosci
 * np. std::string trzyma adres tekstu, ktory w innym procesie nic nie znaczy
 * uwaga: zwyklych wskaznikow (int*, char*) ten test nie wykrywa
 */
static_assert(std::is_trivially_copyable_v<Zgloszenie>, "Zgloszenie: tylko proste dane");
static_assert(std::is_trivially_copyable_v<Usluga>, "Usluga: tylko proste dane");
static_assert(std::is_trivially_copyable_v<Odpowiedz>, "Odpowiedz: tylko proste dane");

/*
 * rozmiar dla msgsnd() i msgrcv()
 * caly komunikat bez pola mtype
 */
template <typename T>
constexpr std::size_t rozmiar_tresci() {
    return sizeof(T) - sizeof(long);
}

/*
 * mtype pracownika danego punktu
 * 0-4 -> 1-5
 */
long typ_pracownika(int punkt);

/*
 * nazwa do logow
 */
const char* nazwa_wyniku(Wynik wynik);

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_KOMUNIKATY_H