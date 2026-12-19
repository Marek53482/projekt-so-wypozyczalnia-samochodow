# Architektura symulacji – Wypożyczalnia samochodów

## 1. Procesy

Każda rola jest osobnym programem uruchamianym przez fork() + exec().
Proces startowy nie prowadzi symulacji (brak centralizacji, wymaganie 4.1g).

| Program       | Liczba procesów | Odpowiedzialność |
|---------------|-----------------|------------------|
| wypozyczalnia | 1               | walidacja parametrów, tworzenie IPC, losowanie floty, uruchomienie procesów, wait(), sprzątanie IPC |
| kierownik     | 1               | polecenia z klawiatury → sygnały 1/2/3 |
| rezerwacja    | 1               | rezerwacje klas aut, rezerwacja w innym punkcie, informacja o punkcie zwrotu; wyłączana sygnałem 2 |
| kasa          | 1               | naliczanie opłat, kaucje, podsumowanie finansowe |
| pracownik     | 5 (W1–W5)       | obsługa klienta, weryfikacja kierowcy, wydanie i odbiór auta, protokół; wątek sprzątający auta |
| generator     | 1               | tworzenie klientów w losowych momentach, limit liczby klientów, wait() |
| klient        | N               | jedna grupa 1–9 osób z jednym kierowcą: (rezerwacja) → wypożyczenie → jazda → zwrot |
| logger        | 1               | jedyny zapis do pliku logów (dane przez FIFO), kolorowanie terminala |

### Drzewo procesów
    wypozyczalnia
    |- logger
    |- kierownik
    |- rezerwacja
    |- kasa
    |- pracownik W1 ... pracownik W5
    `- generator
         `- klient, klient, ...

### Uzasadnienie
- Klient = grupa: umowę podpisuje jeden kierowca, liczba osób decyduje tylko o klasie auta.
- Generator odbiera kończących klientów przez wait(), co zapobiega procesom zombie
  i pozwala pilnować limitu procesów użytkownika (ulimit -u).
- Logger jako jedyny pisze do pliku: linie z różnych procesów się nie przeplatają.