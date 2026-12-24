#ifndef PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_BLEDY_H
#define PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_BLEDY_H

#include <exception>
#include <stdexcept>
#include <string>
#include <system_error>

/*
 * klasa dziedziczaca po system_error
 * wyjatek zglaszany gdy funkcja systemowa zakonczy sie bledem
 * przechowuje nazwe funkcji i kod errno
 */
class BladSystemowy : public std::system_error {
    public:
        BladSystemowy(const std::string& funkcja, int kod_errno);
};

/*
 * wyjatek zglaszany gdy zostana podane nieprawidlowe dane
 * errno nie ma znaczenia
 * wazny jest opis bledu
 */
class BladDanych : public std::invalid_argument {
    public:
        using std::invalid_argument::invalid_argument;
};

/*
 * wypisuje komunikat bledu przez perror() i rzuca BladSystemowy
 * [[noreturn]] - informacja dla kompilatora zeby nie bylo bledu ze nie ma return
 * z tej funkcji nie ma powrotu - rzuca wyjatek (bilet w jedna strone)
 */
[[noreturn]] void zglos_blad(const std::string& funkcja);

/*
 * sprawdza wynik funkcji systemowej
 * przy bledzie wywoluje zglos_blad()
 * jak nie ma bledu to zwraca wynik bez zmian
 */
template <typename T>
T sprawdz(T wynik, const char* funkcja) {
    if (wynik == static_cast<T>(-1)) {
        zglos_blad(funkcja);
    }

    return wynik;
}

/*
 * wspolna obsluga wyjatku na koncu main() - wypisuje komunikat na stderr
 * zwraca kod wyjscia programu
 */
int obsluz_wyjatek(const std::exception& e);

#endif //PROJEKT_SO_WYPOZYCZALNIA_SAMOCHODOW_BLEDY_H