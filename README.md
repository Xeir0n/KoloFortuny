# Koło Fortuny

Gra konsolowa w C++ dla 1–3 osób przy jednym komputerze. Rozgrywka trwa od 1 do 10 rund. Program losuje hasła bez powtórzeń z trzech kategorii — informatyki, sportu i geografii.

## Kompilacja i uruchomienie

Wystarczy kompilator obsługujący C++11 lub nowszy standard. Kod i baza 18 haseł znajdują się w [src/main.cpp](src/main.cpp). Polecenia wykonaj w głównym folderze repozytorium.

**Windows (PowerShell)**

```powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic src/main.cpp -o kolo-fortuny.exe
.\kolo-fortuny.exe
```

**Linux lub macOS**

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic src/main.cpp -o kolo-fortuny
./kolo-fortuny
```

## Jak grać

Podaj liczbę graczy, ich imiona i liczbę rund. Hasła wpisuj bez polskich znaków. Wielkość liter nie ma znaczenia.

1. **Zakręć kołem** — jeśli wylosujesz pole punktowe, wpisz jedną literę od A do Z. Za każde jej wystąpienie dostajesz wartość pola. Przykładowo dwa trafienia na polu 300 dają 600 punktów. Po trafieniu grasz dalej, po pudle kolejka przechodzi na następną osobę.
2. **Odgadnij całe hasło** — poprawna odpowiedź kończy rundę bez dodatkowych punktów. Błędna odpowiedź oznacza utratę kolejki.
3. **Zakończ grę** — przerywa rozgrywkę i wyświetla dotychczasowe wyniki.

Pole **STOP** oznacza utratę kolejki. **BANKRUT** dodatkowo zeruje cały wynik gracza, łącznie z punktami z poprzednich rund.

Runda kończy się również po odkryciu ostatniej litery. Punkty przechodzą do kolejnej rundy, a lista wykorzystanych liter jest czyszczona. Wygrywa osoba z największą liczbą punktów. W razie remisu program pokazuje wszystkich zwycięzców.
