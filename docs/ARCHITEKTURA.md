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
| Kolejka zgłoszeń | 'Z' | mtype = numer punktu: 1–5 pracownik W1–W5 | klient → pracownik |
| Kolejka usług | 'U' | mtype = adresat: 6 rezerwacja, 7 kasa | klient, pracownik → rezerwacja, kasa |
| Kolejka odpowiedzi | 'O' | mtype = PID pytającego | rezerwacja, kasa, pracownik, klient |
| FIFO logów | – | jedna linia logu = jeden write() (≤ PIPE_BUF, zapis atomowy) | wszyscy → logger |
| Mutex + zmienna warunkowa (pthread) | – | lista aut do sprzątania w procesie pracownika | wątki pracownika |

Kierunki komunikacji (zawsze w jedną stronę):

    klient    -> rezerwacja
    klient    -> pracownik Wx
    pracownik -> kasa
    pracownik -> rezerwacja

### Komunikaty

| Struktura | Kolejka | Rodzaje |
|---|---|---|
| Zgloszenie | 'Z' | wypożyczenie, zwrot |
| Usluga | 'U' | rezerwacja: zarezerwuj, anuluj, znajdź inny punkt, wskaż punkt zwrotu; kasa: zablokuj kaucję, rozlicz zwrot |
| Odpowiedz | 'O' | ok, kierowca odrzucony, brak aut, auto w innym punkcie, punkt zamknięty, rezerwacje wyłączone |

- Proces nigdy nie czeka na kolejkę, trzymając semafor SEM_STAN: zajmuje semafor,
  zmienia stan, zwalnia semafor i dopiero wtedy wysyła lub odbiera komunikat.
- Kto wysłał pytanie, ten zawsze odbiera odpowiedź. Nieodebrane odpowiedzi zapchałyby kolejkę.


### Założenia
- Klucze: ftok("wypozyczalnia.key", litera); plik tworzy proces startowy (creat), na końcu unlink.
- Tworzenie: IPC_CREAT | IPC_EXCL | 0600 (tylko właściciel; błąd, jeśli struktura już istnieje).
- Brak busy waiting: procesy czekają w msgrcv(), semop(), read() z FIFO, pthread_cond_wait().
- Jeden mutex na całą flotę: przekierowanie do innego punktu zmienia dwa punkty naraz,
  osobne zamki na punkt groziłyby zakleszczeniem.
- Trzy kolejki zamiast jednej: pełna kolejka zgłoszeń nie może zablokować pracownika,
  który pyta kasę lub rezerwację (kolejka usług) albo odpowiada klientowi (kolejka odpowiedzi).
- Kasa i rezerwacja nie wysyłają pytań do innych procesów, więc zawsze opróżniają kolejkę usług.
  Nie powstaje cykl oczekiwania, czyli warunek konieczny zakleszczenia.
- Sprzątanie: shmctl/semctl/msgctl(IPC_RMID), unlink FIFO i pliku klucza.
- Semafor zajmuje obiekt klasy Blokada: P w konstruktorze, V w destruktorze, więc zwalnia się
  także przy wyjątku. SEM_UNDO zwalnia go, gdy proces zginie.

## 3. Czas symulacji

- Skala: parametr „ms na 1 godzinę symulacji”; moment startu zapisany w pamięci dzielonej,
  każdy proces sam wylicza bieżącą godzinę.
- Jazda klienta i sprzątanie auta = nanosleep() na losowy czas (brak busy waiting);
  sygnał przerywa nanosleep() (EINTR), co wykorzystuje sygnał 3.
- Wypożyczenie maks. 24 h, rezerwacja maks. 23 h czasu symulacji.
- Koniec dnia: generator przestaje tworzyć klientów, klienci oddają auta,
  proces startowy kończy pozostałe procesy (SIGTERM, wait()) i usuwa IPC.

## 4. Sygnały

| Polecenie | Sygnał | Odbiorca | Reakcja |
|---|---|---|---|
| Kierownik: 1 Wx | SIGUSR1 | pracownik punktu Wx | punkt zamknięty, klienci kierowani do innego punktu |
| Kierownik: 2 | SIGUSR2 | rezerwacja | rezerwacje wyłączone |
| Kierownik: 3 | SIGUSR1 | grupa procesów klientów (kill(-pgid)) | natychmiastowy zwrot aut |
| Ctrl+C | SIGINT | proces startowy (dzieci ignorują) | łagodne zakończenie i sprzątanie IPC |
| – | SIGTERM | każdy proces | porządne zakończenie |

- PID-y odbiorców zapisane w pamięci dzielonej przy starcie procesów.
- Handlery (sigaction) tylko ustawiają flagi volatile sig_atomic_t; reakcja w pętli głównej.
- Sygnały 1/2/3 ustawiają też flagi w pamięci dzielonej (stan trwały, widoczny dla wszystkich).

## 5. Plan testów

| Nr | Test | Oczekiwany wynik | Weryfikacja |
|---|---|---|---|
| T1 | Duża liczba klientów, szybka skala czasu | limit procesów nieprzekroczony, brak zombie, auto nigdy nie wydane dwóm klientom | ps, logi |
| T2 | Minimalna flota (K = 1) | brak zakleszczenia, każdy klient kończy (auto, przekierowanie lub odmowa) | logi |
| T3 | Sygnał 1 w trakcie | brak wypożyczeń/zwrotów w zamkniętym punkcie po sygnale, auta nie giną | logi |
| T4 | Sygnał 2 w trakcie | brak nowych rezerwacji po sygnale | logi |
| T5 | Sygnał 3 w trakcie | po chwili 0 aut wypożyczonych | logi |
| T6 | Zakończenie normalne i Ctrl+C | brak struktur IPC, procesów, FIFO i pliku klucza | ipcs, ps, ls |

Niezmienniki: stała liczba aut; na końcu suma zablokowanych kaucji = 0.

## 6. Parametry uruchomienia

Postać: `./wypozyczalnia nazwa=wartosc ...`, kolejność dowolna, pominięte mają wartość domyślną.

| Nazwa | Zakres | Domyślnie | Znaczenie |
|---|---|---|---|
| klienci | 1–100000 | 100 | liczba klientów w ciągu dnia |
| jednoczesnie | 1–100000 | 50 | ilu klientów może działać naraz |
| godziny | 1–24 | 24 | długość dnia |
| ms | 10–60000 | 500 | ile milisekund trwa godzina symulacji |
| K1–K6 | 0–25 | 15, 15, 10, 10, 8, 4 | limity aut klas A, B, C, D, SUV, VAN |

- Dane są sprawdzane przed utworzeniem procesów i struktur IPC. Błąd kończy program
  komunikatem i instrukcją użycia (wyjątek BladDanych).
- Liczba klientów działających naraz jest porównywana z limitem procesów użytkownika
  (getrlimit), pomniejszonym o procesy i wątki, które już działają.

## 7. Logi

Format linii: `[godzina symulacji] NAZWA PID: tekst`, np. `[05:32] PRACOWNIK W3 4310: wydano auto 12`.
Przed startem dnia zamiast godziny jest `--:--`.

- Procesy wywołują zapisz_log(), które wysyła całą linię jednym write() do FIFO.
  Linie są krótsze niż PIPE_BUF, więc zapis jest niepodzielny.
- Logger przepisuje dane do pliku wypozyczalnia.log bez zmian, a na terminalu koloruje linie
  według nazwy procesu.
- Logger kończy się, gdy nikt nie ma FIFO otwartego do zapisu (read() zwraca 0). Proces startowy
  trzyma je otwarte, aż skończą się wszystkie pozostałe procesy, więc Logger kończy się ostatni.
- Czas pochodzi z CLOCK_MONOTONIC, więc zmiana godziny w systemie nie wpływa na symulację.