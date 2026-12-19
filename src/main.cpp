#include <fcntl.h>    // open(), O_RDONLY
#include <iostream>   // std::cout
#include <unistd.h>   // getpid(), getppid()

#include "../include/bledy.h"

int main() {
    try {
        std::cout << "PID procesu: " << getpid() << ", PID rodzica: " << getppid() << '\n';

        int fd = sprawdz(open("/nie/ma/takiego/pliku", O_RDONLY), "open");

        std::cout << "Tego nie powinno byc widac, fd = " << fd << '\n';
        return 0;
    } catch (const std::exception& e) {
        return obsluz_wyjatek(e);
    }
}