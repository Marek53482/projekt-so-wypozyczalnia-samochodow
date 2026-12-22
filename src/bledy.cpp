#include "../include/bledy.h"

#include <cerrno>
#include <cstdio> // std::perror
#include <cstdlib> // EXIT_FAILURE
#include <iostream>
#include <unistd.h> // getpid()

/*
 * konstruktor
 * std::generic_category() - informuje ze to jest zwykle errno
 */
BladSystemowy::BladSystemowy(const std::string &funkcja, int kod_errno)
    : std::system_error(kod_errno, std::generic_category(), funkcja){}

void zglos_blad(const std::string &funkcja) {
    const int kod = errno; // kopiujemy od razu, bo kolejne wywolania moga zmienic errno
    std::perror(funkcja.c_str()); // np. "open: No such a file or directory"
    throw BladSystemowy(funkcja, kod);
}

int obsluz_wyjatek(const std::exception& e) {
    std::cerr << "[PID " << getpid() << "] Blad krytyczny: " << e.what() << "\n"; // std::cerr - standardowe wyjscie bledow
    return EXIT_FAILURE;
}