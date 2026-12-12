# Temat 6 – Serwis komputerów

## Informacje o projekcie
* **Autor:** Kacper Uchyła
* **Numer albumu:** 158248
* **Grupa laboratoryjna:** [6]
* **Przedmiot:** Systemy Operacyjne (2026/2027)
* **Repozytorium GitHub:** [https://github.com/K-uchyla/SO-projekt.git]

---

## 1. Opis ogólny
W Krakowie znajduje się serwis komputerów czynny w godzinach od $T_p$ do $T_k$. Serwis obsługuje wyłącznie komputery wybranych marek ze zbioru 26 marek oznaczonych literami od `A` do `Z`:
* **Marki obsługiwane standardowo:** `A`, `E`, `I`, `O`, `U`.
* **Marka obsługiwana warunkowo:** `Y` – komputery tej marki są przyjmowane do serwisu wyłącznie pod warunkiem, że w kolejce do naprawy nie ma aktualnie żadnego komputera marki `U`.
* **Pozostałe marki (20 marek z zakresu A–Z):** nie są obsługiwane.

W serwisie znajdują się **4 stanowiska naprawcze**, obsługiwane przez techników IT, z następującym podziałem:
* **Stanowisko 1:** naprawa komputerów marek `A` oraz `E`.
* **Stanowisko 2:** naprawa komputerów marki `I`.
* **Stanowisko 3:** naprawa komputerów marki `O`.
* **Stanowisko 4:** naprawa komputerów marek `U` oraz `Y`.

---

## 2. Zasady obsługi klientów i przebieg naprawy
Klienci z komputerami (marek z zakresu `A–Z`) pojawiają się w serwisie w losowych momentach czasu – również poza godzinami otwarcia. Obowiązują następujące reguły:

1. **Weryfikacja marki i kolejki:** Obsługiwane są tylko marki `A`, `E`, `I`, `O`, `U` oraz warunkowo `Y` (gdy brak komputerów marki `U` w kolejce).
2. **Limit roboczogodzin:** W danym dniu serwis dysponuje z góry określoną liczbą roboczogodzin przeznaczoną na naprawy na stanowiskach 1–4. Po wyczerpaniu tego limitu kolejni klienci nie są obsługiwani (komputery nie są przyjmowane).
3. **Przychodzenie poza godzinami pracy:** Jeśli klient pojawi się przed otwarciem serwisu, może poczekać w kolejce w dwóch przypadkach:
   * komputer posiada **usterkę krytyczną** (zdefiniowane w sekcji 4), lub
   * czas pozostały do otwarcia serwisu jest krótszy niż $T_1$.
4. **Wycena i szacowanie czasu:** Czas naprawy zależy od konkretnej marki oraz zakresu prac. Pracownik serwisu (obsługa klienta) na podstawie zgłoszonego zakresu ustala indywidualnie przybliżony czas naprawy oraz przewidywany koszt w oparciu o cennik.
5. **Akceptacja warunków:** Klient musi zaakceptować szacowany czas oraz koszt naprawy. Około **5%** klientów nie akceptuje przedstawionych warunków i opuszcza serwis bez oddania sprzętu do naprawy.
6. **Diagnostyka i dodatkowe usterki:** W około **20%** przypadków podczas diagnostyki na stanowisku naprawczym wykrywane są dodatkowe usterki kwalifikujące się do naprawy. Technik IT przekazuje tę informację do pracownika serwisu, który kontaktuje się z klientem w celu ustalenia, czy rozszerzyć zakres prac. Około **25%** klientów nie wyraża zgody na dodatkowe naprawy. Rozszerzenie zakresu może (choć nie musi) wydłużyć czas naprawy.
7. **Zakończenie naprawy i odbiór:** Po wykonaniu naprawy technik IT przekazuje pracownikowi serwisu formularz z zakresem wykonanych prac. Pracownik serwisu ustala ostateczną kwotę za usługę i informuje klienta o możliwości odbioru. Klient uiszcza opłatę w kasie, następnie odbiera komputer od pracownika serwisu i opuszcza placówkę.

---

## 3. Zasady działania stanowisk bezpośredniej obsługi klientów
Stanowiska obsługiwane przez pracowników serwisu działają według następujących zasad:
* W serwisie znajdują się **2 stanowiska obsługi klientów**, przy czym zawsze działa co najmniej **1 stanowisko**.
* Klienci ustawiają się w kolejce zgodnie z zasadą **„najkrótszej kolejki”**.
* Jeżeli w kolejce oczekuje więcej niż $K_1$ klientów (gdzie $K_1 \ge 4$), otwierane jest drugie stanowisko obsługi.
* Drugie stanowisko jest zamykane, gdy łączna liczba klientów we wszystkich kolejkach jest mniejsza lub równa $4$. Zamykane jest stanowisko, do którego w danym momencie stoi mniej klientów, przy czym zamykane stanowisko musi dokończyć obsługę wszystkich klientów stojących już w jego kolejce.

---

## 4. Cennik usług i usterki krytyczne
Poniższa tabela zawiera cennik 20 usług serwisowych (wraz z oznaczeniem **3 usterek krytycznych**, uprawniających do oczekiwania przed otwarciem serwisu):

| Lp. | Nazwa usługi | Szacowany koszt (PLN) | Usterka krytyczna |
| :-: | :--- | :---: | :---: |
| 1 | Naprawa zwarcia na płycie głównej (brak zasilania) | 350 | **Tak** |
| 2 | Odzyskiwanie danych z uszkodzonego dysku SSD/HDD | 400 | **Tak** |
| 3 | Usunięcie skutków zalania cieczą i czyszczenie ultradźwiękowe | 300 | **Tak** |
| 4 | Wymiana dysku twardego / SSD | 150 | Nie |
| 5 | Rozbudowa lub wymiana pamięci RAM | 80 | Nie |
| 6 | Czyszczenie układu chłodzenia i wymiana pasty termoprzewodzącej | 120 | Nie |
| 7 | Wymiana zasilacza komputerowego | 100 | Nie |
| 8 | Wymiana matrycy w laptopie | 250 | Nie |
| 9 | Wymiana klawiatury w laptopie | 180 | Nie |
| 10 | Naprawa lub wymiana gniazda zasilania | 160 | Nie |
| 11 | Wymiana zawiasów lub elementów obudowy | 200 | Nie |
| 12 | Instalacja i konfiguracja systemu operacyjnego | 150 | Nie |
| 13 | Usuwanie złośliwego oprogramowania (wirusów) | 120 | Nie |
| 14 | Aktualizacja i naprawa BIOS/UEFI | 140 | Nie |
| 15 | Wymiana karty graficznej i instalacja sterowników | 110 | Nie |
| 16 | Wymiana procesora | 130 | Nie |
| 17 | Wymiana baterii w laptopie | 90 | Nie |
| 18 | Naprawa lub wymiana karty sieciowej (Wi-Fi / Ethernet) | 100 | Nie |
| 19 | Naprawa układu audio / wymiana głośników | 130 | Nie |
| 20 | Pełna diagnostyka sprzętowa i testy obciążeniowe | 90 | Nie |

---

## 5. Sterowanie symulacją (obsługa sygnałów)
Kierownik serwisu może ingerować w pracę placówki poprzez wysyłanie sygnałów systemowych:

* **Sygnał 1 (do technika IT) – zamknięcie stanowiska:** Zamyka wybrane stanowisko naprawcze. Jeśli technik IT jest w trakcie naprawy komputera, kończy ją zgodnie z ustalonym zakresem, a następnie zamyka stanowisko. Pozostałe oczekujące komputery – o ile to możliwe – zostają przekierowane na inne stanowiska.
* **Sygnał 2 (do technika IT) – przyspieszenie naprawy:** Przyspiesza czas naprawy na wskazanym stanowisku o **50%**. Sygnał jest akceptowany tylko wtedy, gdy stanowisko pracuje w trybie normalnym; kolejne próby przyspieszenia są ignorowane.
* **Sygnał 3 (do technika IT) – przywrócenie normalnego tempa:** Przywraca pierwotny czas naprawy na wskazanym stanowisku. Sygnał jest przyjmowany wyłącznie wtedy, gdy proces otrzymał wcześniej Sygnał 2.
* **Sygnał 4 – pożar (ewakuacja):** Zamyka natychmiast cały serwis. Technicy IT, pracownicy obsługi klienta oraz kasa przerywają pracę, a wszyscy obecni natychmiast opuszczają serwis.

---

## 6. Architektura i założenia techniczne
* **Język i środowisko:** Program napisany w języku C/C++, kompilujący się i uruchamiający na serwerze `torus.uck.pk.edu.pl`.
* **Model wieloprocesowy:** Symulacja unikająca rozwiązań scentralizowanych – realizowana na niezależnych procesach uruchamianych za pomocą funkcji `fork()` oraz `exec()`.
* **Programy (role w symulacji):**
  1. `kierownik` – zarządza czasem pracy serwisu, inicjuje symulację i wysyła sygnały sterujące.
  2. `pracownik_serwisu` – obsługuje klientów na stanowiskach obsługi (1–2), wycenia naprawy, pośredniczy w kontakcie z technikiem IT oraz wydaje naprawiony sprzęt.
  3. `technik_it` – realizuje diagnostykę i naprawy na stanowiskach 1–4, obsługuje sygnały od kierownika.
  4. `kasjer` – przyjmuje płatności od klientów przed odbiorem sprzętu.
  5. `klient` – generuje zgłoszenia dla różnych marek komputerów, decyduje o akceptacji kosztów oraz dodatkowych napraw, opłaca usługę i odbiera sprzęt.
* **Mechanizmy systemowe:** Synchronizacja procesów z użyciem mechanizmów systemowych (semafory, pamięć dzielona, kolejki komunikatów) bez stosowania aktywnego oczekiwania (*busy waiting*), obsługa błędów za pomocą `perror()` i `errno`, walidacja danych wejściowych oraz czyszczenie wszystkich zasobów IPC po zakończeniu symulacji.
* **Logowanie:** Raport z przebiegu symulacji (logi zdarzeń) zapisywany jest w pliku (lub plikach) tekstowych.