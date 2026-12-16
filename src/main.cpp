#include <iostream>
#include <unistd.h> // funkcje systemowe POSIX

int main() {
    std::cout << "Wypozyczalnia - test srodowiska\n";
    std::cout << "PID procesu: " << getpid() <<", PID rodzica: " << getppid() << "\n";
}
