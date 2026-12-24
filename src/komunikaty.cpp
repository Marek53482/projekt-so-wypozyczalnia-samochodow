#include "../include/komunikaty.h"

long typ_pracownika(int punkt) {
    return punkt + 1;
}

const char* nazwa_wyniku(Wynik wynik) {
    switch (wynik) {
        case Wynik::OK: return "ok";
        case Wynik::KIEROWCA_ODRZUCONY: return "kierowca odrzucony";
        case Wynik::BRAK_AUT: return "brak aut";
        case Wynik::INNY_PUNKT: return "auto w innym punkcie";
        case Wynik::PUNKT_ZAMKNIETY: return "punkt zamkniety";
        case Wynik::REZERWACJE_WYLACZONE: return "rezerwacje wylaczone";
    }
    return "nieznany";
}