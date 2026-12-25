#include <array>
#include <climits> // PIPE_BUF
#include <fcntl.h> // open()
#include <unistd.h> // read() write() close()

#include "../include/bledy.h"
#include "../include/definicje.h"

namespace {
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

/**/
int main() {
    try {
        const int fifo = sprawdz(open(PLIK_FIFO, O_RDONLY), "open fifo");
        const int plik = sprawdz(open(PLIK_LOGU, O_WRONLY | O_CREAT | O_TRUNC, PRAWA_IPC), "open log");

        std::array<char, PIPE_BUF> bufor;
        while (true) {
            const ssize_t ile = sprawdz(read(fifo, bufor.data(), bufor.size()), "read");
            if (ile == 0) {
                break; // nikt juz nie ma otwartego fifo do zapisu
            }
            zapisz_calosc(plik, bufor.data(), static_cast<std::size_t>(ile));
            zapisz_calosc(STDOUT_FILENO, bufor.data(), static_cast<std::size_t>(ile));
        }

        sprawdz(close(plik), "close log");
        sprawdz(close(fifo), "close fifo");

        return 0;
    } catch (std::exception& e) {
        return obsluz_wyjatek(e);
    }
}