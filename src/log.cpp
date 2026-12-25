#include "../include/log.h"

#include <cerrno>
#include <cstdio> // std::snprintf
#include <fcntl.h> // open()
#include <unistd.h> // write() close() getpid()

#include "../include/bledy.h"
#include "../include/czas.h"
#include "../include/definicje.h"

namespace {
/*
 * dane procesu
 * ustawiane raz na poczatku
 */
int fd_log = -1;
std::string podpis;
timespec start_zegara{};
int ms_godziny = 0; // 0 = zegar jeszcze nie ustawiony

std::string godzina() {
    if (ms_godziny == 0) {
        return "--:--";
    }
    const int minuty = minuty_symulacji(start_zegara, ms_godziny);
    char tekst[32];
    std::snprintf(tekst, sizeof(tekst), "%02d:%02d", minuty / 60, minuty % 60);
    return tekst;
}

} // namespace

void otworz_log(const std::string& nazwa) {
    podpis = nazwa + " " + std::to_string(getpid());
    fd_log = sprawdz(open(PLIK_FIFO, O_WRONLY | O_CLOEXEC), "open fifo");
}

void ustaw_zegar_log(const timespec& start, int ms_na_godzine) {
    start_zegara = start;
    ms_godziny = ms_na_godzine;
}

void zapisz_log(const std::string& tekst) {
    const std::string linia = "[" + godzina() + "] " + podpis + ": " + tekst + "\n";
    ssize_t wynik;
    do {
        wynik = write(fd_log, linia.data(), linia.size());
    } while (wynik == -1 && errno == EINTR); // sygnal przerwal zapis - ponowna proba

    sprawdz(wynik, "write log");
}

void zamknij_log() {
    sprawdz(close(fd_log), "close log");
}