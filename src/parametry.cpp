#include "../include/parametry.h"

#include <charconv> // std::from_chars
#include <filesystem>
#include <iostream>
#include <string>
#include <sys/resource.h> // getrlimit()
#include <sys/stat.h> // stat()
#include <unistd.h> // getuid()

#include "../include/bledy.h"

namespace {

/*
 * zamienia tekst na liczbe i sprawdza zakres
 */
int wczytaj_liczbe(const std::string& nazwa, const std::string& tekst, int min, int max) {
    int liczba = 0;
    const char* koniec = tekst.data() + tekst.size();
    const auto [stop, blad] = std::from_chars(tekst.data(), koniec, liczba);

    // stop != konie - po liczbie zostaly jakies znaki np. "12abc"
    if (blad != std::errc{} || stop != koniec || liczba < min || liczba > max) {
        throw BladDanych(nazwa + "=" + tekst + ": oczekiwano liczby calkowitej od "
                         + std::to_string(min) + " do " + std::to_string(max));
    }
    return liczba;
}

void ustaw_parametr(Parametry& p, const std::string& nazwa, const std::string& tekst) {
    if (nazwa == "klienci") {
        p.klienci = wczytaj_liczbe(nazwa, tekst, 1, 100000);
    } else if (nazwa == "jednoczesnie") {
        p.jednoczesnie = wczytaj_liczbe(nazwa, tekst, 1, 100000);
    } else if (nazwa == "godziny") {
        p.godziny = wczytaj_liczbe(nazwa, tekst, 1, 24);
    } else if (nazwa == "ms") {
        p.ms = wczytaj_liczbe(nazwa, tekst, 10, 60000);
    } else if (nazwa.size() == 2 && nazwa[0] == 'K' && nazwa[1] >= '1' && nazwa[1] <= '6') {
        const int max = LICZBA_PUNKTOW * MAX_AUT_KLASY_W_PUNKCIE;
        p.limity.at(nazwa[1] - '1') = wczytaj_liczbe(nazwa, tekst, 0, max);
    } else {
        throw BladDanych("nieznany parametr: " + nazwa);
    }
}

/*
 * liczy procesy i watki uzytkownika
 * limit systemowy obejmuje jedno i drugie
 * kazdy proces ma katalog /proc/PID
 * kazdy jego watek katalog /proc/PID/task/TID
 */
int policz_procesy_uzytkownika() {
    int ile = 0;
    for (const auto& wpis : std::filesystem::directory_iterator("/proc")) {
        const char pierwszy = wpis.path().filename().string().front();
        if (pierwszy < '0' || pierwszy > '9') {
            continue; // to nie jest katalog procesu
        }

        // blad pomijamy celowo - proces mogl sie zakonczyc w trakcie liczenia
        struct stat info{};
        if (stat(wpis.path().c_str(), &info) == -1 || info.st_uid != getuid()) {
            continue;
        }

        std::error_code blad;
        std::filesystem::directory_iterator watek(wpis.path() / "task", blad);
        const std::filesystem::directory_iterator koniec;
        while (!blad && watek != koniec) {
            ++ile;
            watek.increment(blad);
        }
    }
    return ile;
}

} // namespace

Parametry wczytaj_parametry(int argc, char* argv[]) {
    Parametry p;
    for (int i = 0; i < LICZBA_KLAS; ++i) {
        p.limity.at(i) = KLASY.at(i).domyslny_limit;
    }

    // argv[0] to nazwa programu, parametry sa od argv[1]
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        const std::size_t rowna_sie = argument.find('=');
        if (rowna_sie == std::string::npos) {
            throw BladDanych("\"" + argument + "\": oczekiwano postaci nazwa=wartosc");
        }
        ustaw_parametr(p, argument.substr(0, rowna_sie), argument.substr(rowna_sie + 1));
    }
    return p;
}

void sprawdz_limit_procesow(int jednoczesnie) {
    rlimit limit{};
    sprawdz(getrlimit(RLIMIT_NPROC, &limit), "getrlimit");
    if (limit.rlim_cur == RLIM_INFINITY) {
        return;
    }

    const long zajete = policz_procesy_uzytkownika();
    const long wolne = static_cast<long>(limit.rlim_cur) - zajete - STALE_PROCESY - ZAPAS_PROCESOW;
    if (jednoczesnie > wolne) {
        throw BladDanych("jednoczesnie=" + std::to_string(jednoczesnie)
                         + ": za duzo procesow, limit uzytkownika to " + std::to_string(limit.rlim_cur)
                         + ", zajete " + std::to_string(zajete)
                         + ", mozna podac najwyzej " + std::to_string(wolne > 0 ? wolne : 0));
    }
}

void wypisz_uzycie() {
    std::cerr << "Uzycie: ./wypozyczalnia [nazwa=wartosc]...\n"
              << "  klienci=1-100000       liczba klientow w ciagu dnia\n"
              << "  jednoczesnie=1-100000  ilu klientow moze dzialac naraz\n"
              << "  godziny=1-24           dlugosc dnia\n"
              << "  ms=10-60000            ile milisekund trwa godzina symulacji\n"
              << "  K1=0-25 ... K6=0-25    limity aut klas A, B, C, D, SUV, VAN\n"
              << "Przyklad: ./wypozyczalnia klienci=200 ms=100 K6=1\n";
}