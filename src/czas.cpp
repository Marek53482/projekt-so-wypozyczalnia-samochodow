#include "czas.h"
#include "bledy.h"

timespec teraz() {
    timespec t{};
    sprawdz(clock_gettime(CLOCK_MONOTONIC, &t), "clock_gettime");
    return t;
}

int minuty_symulacji(const timespec& start, int ms_na_godzine) {
    const timespec t = teraz();
    const long long ms = (t.tv_sec - start.tv_sec) * 1000LL + (t.tv_nsec - start.tv_nsec) / 1000000;
    return static_cast<int>(ms * 60 / ms_na_godzine);
}