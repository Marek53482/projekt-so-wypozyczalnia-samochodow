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

## 2. Komunikacja i synchronizacja

| Mechanizm | Klucz ftok | Zawartość / zastosowanie | Kto używa |
|---|---|---|---|
| Pamięć dzielona | 'S' | flota aut, stan punktów W1–W5, flagi sygnałów 1/2/3, liczniki | pracownicy, rezerwacja, kierownik, wypozyczalnia |
| Semafor SEM_STAN (mutex, 1) | 'M' | wyłączny dostęp do pamięci dzielonej | wszyscy używający pamięci dzielonej |
| Kolejka zgłoszeń | 'Z' | mtype = adresat: 1–5 pracownik W1–W5, 6 rezerwacja, 7 kasa | klient, pracownik |
| Kolejka odpowiedzi | 'O' | mtype = PID pytającego | rezerwacja, kasa, pracownik, klient |
| FIFO logów | – | jedna linia logu = jeden write() (≤ PIPE_BUF, zapis atomowy) | wszyscy → logger |
| Mutex + zmienna warunkowa (pthread) | – | lista aut do sprzątania w procesie pracownika | wątki pracownika |

Kierunki komunikacji (zawsze w jedną stronę):

    klient    -> rezerwacja
    klient    -> pracownik Wx
    pracownik -> kasa
    pracownik -> rezerwacja

### Założenia
- Klucze: ftok("wypozyczalnia.key", litera); plik tworzy proces startowy (creat), na końcu unlink.
- Tworzenie: IPC_CREAT | IPC_EXCL | 0600 (tylko właściciel; błąd, jeśli struktura już istnieje).
- Brak busy waiting: procesy czekają w msgrcv(), semop(), read() z FIFO, pthread_cond_wait().
- Jeden mutex na całą flotę: przekierowanie do innego punktu zmienia dwa punkty naraz,
  osobne zamki na punkt groziłyby zakleszczeniem.
- Osobna kolejka odpowiedzi: zapchanie kolejki zgłoszeń nie blokuje wysyłania odpowiedzi.
- Graf oczekiwania jest acykliczny (kasa i rezerwacja nie czekają na nikogo), więc
  w komunikacji komunikatami nie może dojść do zakleszczenia.
- Sprzątanie: shmctl/semctl/msgctl(IPC_RMID), unlink FIFO i pliku klucza.