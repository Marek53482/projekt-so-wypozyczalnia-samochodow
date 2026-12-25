#include <array>
#include <climits> // PIPE_BUF
#include <fcntl.h> // open()
#include <string>
#include <unistd.h> // read() write() close()

#include "../include/bledy.h"
#include "../include/definicje.h"

namespace {

struct Kolor {
    const char* nazwa; // tekst ktory stoi za godzina
    const char* kod; // polecenie dla terminala
};

constexpr std::array<Kolor, 7> KOLORY = {{
    {"] START ", "\033[1m"}, // pogrubiony
    {"] KIEROWNIK ", "\033[31m"}, // czerwony
    {"] REZERWACJA ", "\033[36m"}, // blekitny
    {"] KASA ", "\033[33m"}, // zolty
    {"] PRACOWNIK ", "\033[32m"}, // zielony
    {"] GENERATOR ", "\033[35m"}, // fioletowy
    {"] KLIENT ", "\033[34m"}, // niebieski
}};

/*
 * dokleja kolor na poczatku linii
 * wylacza go na koncu
 */
std::string pokoloruj(const std::string& linia) {
    for (const Kolor& k : KOLORY) {
        if (linia.find(k.nazwa) != std::string::npos) {
            return k.kod + linia + "\033[0m";
        }
    }
    return linia;
}

/*
 * write() moze zapisac mniej bajtow niz chcemy
 * dlatego powtarzamy az do konca
 */
void zapisz_calosc(int fd, const char* dane, std::size_t ile) {
    while (ile > 0) {
        const ssize_t zapisane = sprawdz(write(fd, dane, ile), "write");
        dane += zapisane;
        ile -= static_cast<std::size_t>(zapisane);
    }
}

} // namespace

/*
 * logger to jedyny proces ktory pisze do pliku logu
 * czyta z fifo dopoki wszystkie inne procesy zamkna po swojej stronie
 */
int main() {
    try {
        // open() czeka az jakis proces otworzy fifo do zapisu
        const int fifo = sprawdz(open(PLIK_FIFO, O_RDONLY), "open fifo");
        const int plik = sprawdz(open(PLIK_LOGU, O_WRONLY | O_CREAT | O_TRUNC, PRAWA_IPC), "open log");

        std::array<char, PIPE_BUF> bufor;
        std::string zapas; // tekst ktory czeka na koniec linii
        while (true) {
            const ssize_t ile = sprawdz(read(fifo, bufor.data(), bufor.size()), "read");
            if (ile == 0) {
                break; // nikt juz nie ma otwartego fifo do zapisu
            }
            zapisz_calosc(plik, bufor.data(), static_cast<std::size_t>(ile)); // bez kolorow

            zapas.append(bufor.data(), static_cast<std::size_t>(ile));
            std::size_t koniec;

            while ((koniec = zapas.find('\n')) != std::string::npos) {
                const std::string linia = pokoloruj(zapas.substr(0, koniec)) + "\n";
                zapisz_calosc(STDOUT_FILENO, linia.data(), linia.size());
                zapas.erase(0, koniec + 1);
            }
        }

        sprawdz(close(plik), "close log");
        sprawdz(close(fifo), "close fifo");

        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}