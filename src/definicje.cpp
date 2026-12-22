#include "../include/definicje.h"

const OpisKlasy& opis_klasy(KlasaAuta klasa) {
    return KLASY.at(static_cast<std::size_t>(klasa));
}

const char *nazwa_stanu(StanAuta stan) {
    switch (stan) {
        case StanAuta::DOSTEPNE: return "dostepne";
        case StanAuta::ZAREZERWOWANE: return "zarezerwowane";
        case StanAuta::WYPOZYCZONE: return "wypozyczone";
        case StanAuta::SPRZATANE: return "sprzatane";
        case StanAuta::USZKODZONE: return "uszkodzone";
    }
    return "nieznany";
}

std::string nazwa_punktu(int punkt) {
    return "W" + std::to_string(punkt + 1);
}