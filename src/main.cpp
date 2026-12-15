#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <random>
#include <sstream>

using namespace std;

const int MIN_GRACZY = 1;
const int MAX_GRACZY = 3;
const int MIN_RUND = 1;
const int MAX_RUND = 10;
const int BANKRUT = -1;
const int STOP = 0;

struct Gracz {
    string imie;
    int punkty;
};

struct Haslo {
    string kategoria;
    string tekst;
};

string przytnijSpacje(const string& tekst) {
    size_t poczatek = tekst.find_first_not_of(" \t\r");
    if (poczatek == string::npos) {
        return "";
    }
    size_t koniec = tekst.find_last_not_of(" \t\r");
    return tekst.substr(poczatek, koniec - poczatek + 1);
}

string naDuzeLitery(string tekst) {
    // Hasla i zgadywane litery korzystaja z alfabetu A-Z, bez polskich znakow.
    for (char& znak : tekst) {
        if (znak >= 'a' && znak <= 'z') {
            znak = static_cast<char>(znak - 'a' + 'A');
        }
    }
    return tekst;
}

int wczytajLiczbe(const string& komunikat, int minimum, int maksimum) {
    while (true) {
        cout << komunikat;
        string wiersz;
        if (!getline(cin, wiersz)) {
            return -1; // Koniec wejscia, np. zamkniecie konsoli lub pliku.
        }

        istringstream wejscie(wiersz);
        int liczba;
        char dodatkowyZnak;
        if ((wejscie >> liczba) && !(wejscie >> dodatkowyZnak)
            && liczba >= minimum && liczba <= maksimum) {
            return liczba;
        }
        cout << "Podaj jedna liczbe calkowita od " << minimum
             << " do " << maksimum << ".\n";
    }
}

string wczytajTekst(const string& komunikat) {
    while (true) {
        cout << komunikat;
        string tekst;
        if (!getline(cin, tekst)) {
            return "";
        }
        tekst = przytnijSpacje(tekst);
        if (!tekst.empty()) {
            return tekst;
        }
        cout << "Tekst nie moze byc pusty.\n";
    }
}

bool skonfigurujGre(vector<Gracz>& gracze, int& liczbaRund) {
    cout << "Liczba graczy: od " << MIN_GRACZY << " do " << MAX_GRACZY << ".\n";
    int liczbaGraczy = wczytajLiczbe("Podaj liczbe graczy: ", MIN_GRACZY, MAX_GRACZY);
    if (liczbaGraczy == -1) {
        return false;
    }

    for (int i = 0; i < liczbaGraczy; i++) {
        cout << "Gracz " << i + 1 << ":\n";
        string imie = wczytajTekst("Podaj imie: ");
        if (imie.empty()) {
            return false;
        }
        gracze.push_back({imie, 0});
    }

    cout << "Liczba rund: od " << MIN_RUND << " do " << MAX_RUND << ".\n";
    liczbaRund = wczytajLiczbe("Podaj liczbe rund: ", MIN_RUND, MAX_RUND);
    return liczbaRund != -1;
}

map<string, vector<string>> utworzBazeHasel() {
    return {
        {"INFORMATYKA", {
            "KOD ZRODLOWY", "PETLA WHILE", "SYSTEM OPERACYJNY",
            "JEZYK PROGRAMOWANIA", "PAMIEC OPERACYJNA", "SIEC KOMPUTEROWA"
        }},
        {"SPORT", {
            "PILKA NOZNA", "LIGA MISTRZOW", "RZUT WOLNY",
            "BIEG NA ORIENTACJE", "SKOK W DAL", "TENIS STOLOWY"
        }},
        {"GEOGRAFIA", {
            "MORZE BALTYCKIE", "WIELKI KANION", "OCEAN SPOKOJNY",
            "STARY KONTYNENT", "BIEGUN POLNOCNY", "GORY SKALISTE"
        }}
    };
}

int losujLiczbe(int minimum, int maksimum, mt19937& generator) {
    uniform_int_distribution<int> rozklad(minimum, maksimum);
    return rozklad(generator);
}

Haslo wylosujHaslo(map<string, vector<string>>& bazaHasel, mt19937& generator) {
    vector<string> dostepneKategorie;
    for (const auto& wpis : bazaHasel) {
        if (!wpis.second.empty()) {
            dostepneKategorie.push_back(wpis.first);
        }
    }
    if (dostepneKategorie.empty()) {
        return {"", ""};
    }

    int indeksKategorii = losujLiczbe(0, static_cast<int>(dostepneKategorie.size()) - 1, generator);
    string wylosowanaKategoria = dostepneKategorie[indeksKategorii];
    vector<string>& haslaZKategorii = bazaHasel[wylosowanaKategoria];
    int indeksHasla = losujLiczbe(0, static_cast<int>(haslaZKategorii.size()) - 1, generator);
    Haslo wylosowaneHaslo = {wylosowanaKategoria, haslaZKategorii[indeksHasla]};

    // Usuwamy uzyte haslo z puli tej gry, wiec nie moze wrocic w kolejnej rundzie.
    haslaZKategorii.erase(haslaZKategorii.begin() + indeksHasla);
    if (haslaZKategorii.empty()) {
        bazaHasel.erase(wylosowanaKategoria);
    }
    return wylosowaneHaslo;
}

int losujPole(mt19937& generator) {
    const vector<int> kolo = {100, 200, 300, 400, 500, 600, 800, 1000, BANKRUT, STOP};
    int indeks = losujLiczbe(0, static_cast<int>(kolo.size()) - 1, generator);
    return kolo[indeks];
}

string ukryjHaslo(const string& tekstHasla) {
    string plansza = tekstHasla;
    for (char& znak : plansza) {
        if (znak != ' ') {
            znak = '_';
        }
    }
    return plansza;
}

char wczytajLitere(const string& wykorzystane) {
    while (true) {
        string tekst = wczytajTekst("Podaj litere [A-Z, bez polskich znakow]: ");
        if (tekst.empty()) {
            return '\0';
        }
        tekst = naDuzeLitery(tekst);
        if (tekst.size() != 1 || tekst[0] < 'A' || tekst[0] > 'Z') {
            cout << "Podaj dokladnie jedna litere od A do Z.\n";
        } else if (wykorzystane.find(tekst[0]) != string::npos) {
            cout << "Litera " << tekst[0] << " zostala juz wykorzystana. Podaj inna.\n";
        } else {
            return tekst[0];
        }
    }
}

int odkryjLitere(const string& tekstHasla, string& plansza, char litera) {
    int wystapienia = 0;
    for (size_t i = 0; i < tekstHasla.size(); i++) {
        if (tekstHasla[i] == litera) {
            plansza[i] = litera;
            wystapienia++;
        }
    }
    return wystapienia;
}

int nastepnyGracz(int aktualnyGracz, int liczbaGraczy) {
    return (aktualnyGracz + 1) % liczbaGraczy;
}

void wyswietlWyniki(const vector<Gracz>& gracze) {
    cout << "\nWYNIKI:\n";
    for (size_t i = 0; i < gracze.size(); i++) {
        cout << i + 1 << ". " << gracze[i].imie << ": " << gracze[i].punkty << " pkt\n";
    }
}

bool rozegrajRunde(vector<Gracz>& gracze, const Haslo& hasloRundy,
                  int pierwszyGracz, mt19937& generator) {
    string plansza = ukryjHaslo(hasloRundy.tekst);
    string wykorzystane;
    int aktualnyGracz = pierwszyGracz;
    int liczbaGraczy = static_cast<int>(gracze.size());

    while (true) {
        cout << "\nKategoria: " << hasloRundy.kategoria << "\nHaslo: ";
        for (char znak : plansza) {
            cout << znak << ' ';
        }
        cout << "\nWykorzystane litery: " << wykorzystane << '\n';
        cout << "Tura gracza " << aktualnyGracz + 1 << ": " << gracze[aktualnyGracz].imie
             << " | Punkty: " << gracze[aktualnyGracz].punkty << '\n';
        cout << "1. Zakrec kolem\n2. Odgadnij cale haslo\n3. Zakoncz gre\n";
        int akcja = wczytajLiczbe("Wybierz opcje: ", 1, 3);

        switch (akcja) {
            case 1: {
                int pole = losujPole(generator);
                if (pole == BANKRUT) {
                    cout << "BANKRUT! Tracisz wszystkie punkty i kolejke.\n";
                    gracze[aktualnyGracz].punkty = 0;
                    aktualnyGracz = nastepnyGracz(aktualnyGracz, liczbaGraczy);
                    break;
                }
                if (pole == STOP) {
                    cout << "STOP! Tracisz kolejke.\n";
                    aktualnyGracz = nastepnyGracz(aktualnyGracz, liczbaGraczy);
                    break;
                }

                cout << "Wylosowano: " << pole << " pkt\n";
                char litera = wczytajLitere(wykorzystane);
                if (litera == '\0') {
                    return false;
                }
                wykorzystane += litera;
                int wystapienia = odkryjLitere(hasloRundy.tekst, plansza, litera);
                if (wystapienia > 0) {
                    int zdobytePunkty = pole * wystapienia;
                    gracze[aktualnyGracz].punkty += zdobytePunkty;
                    cout << "Trafienie! Litera wystepuje " << wystapienia << " razy.\n";
                    cout << "Zdobywasz " << zdobytePunkty << " pkt i zachowujesz kolejke.\n";
                } else {
                    cout << "Tej litery nie ma w hasle. Tracisz kolejke.\n";
                    aktualnyGracz = nastepnyGracz(aktualnyGracz, liczbaGraczy);
                }
                break;
            }
            case 2: {
                string odpowiedz = wczytajTekst("Podaj cale haslo: ");
                if (odpowiedz.empty()) {
                    return false;
                }
                if (naDuzeLitery(odpowiedz) == hasloRundy.tekst) {
                    cout << "GRATULACJE! Haslo odgadniete: " << hasloRundy.tekst << '\n';
                    return true;
                }
                cout << "Bledne haslo. Tracisz kolejke.\n";
                aktualnyGracz = nastepnyGracz(aktualnyGracz, liczbaGraczy);
                break;
            }
            case 3:
            case -1:
                return false;
        }

        if (plansza == hasloRundy.tekst) {
            cout << "GRATULACJE! Odkryto cale haslo: " << hasloRundy.tekst << '\n';
            return true;
        }
    }
}

void wyswietlZwyciezcow(const vector<Gracz>& gracze, bool zakonczonoWszystkieRundy) {
    if (gracze.empty()) {
        return;
    }
    int najlepszyWynik = gracze[0].punkty;
    for (const Gracz& gracz : gracze) {
        if (gracz.punkty > najlepszyWynik) {
            najlepszyWynik = gracz.punkty;
        }
    }

    int liczbaLiderow = 0;
    for (const Gracz& gracz : gracze) {
        if (gracz.punkty == najlepszyWynik) {
            liczbaLiderow++;
        }
    }
    if (!zakonczonoWszystkieRundy) {
        cout << "Liderzy w chwili przerwania gry:\n";
    } else if (liczbaLiderow > 1) {
        cout << "REMIS! Zwyciezcy:\n";
    } else {
        cout << "ZWYCIEZCA:\n";
    }
    for (const Gracz& gracz : gracze) {
        if (gracz.punkty == najlepszyWynik) {
            cout << gracz.imie << " (" << gracz.punkty << " pkt)\n";
        }
    }
}

int main() {
    cout << "KOLO FORTUNY\nHasla wpisuj bez polskich znakow.\n\n";
    vector<Gracz> gracze;
    int liczbaRund = 0;
    if (!skonfigurujGre(gracze, liczbaRund)) {
        cout << "\nPrzerwano konfiguracje gry.\n";
        return 0;
    }

    random_device zrodlo;
    mt19937 generator(zrodlo());
    map<string, vector<string>> bazaHasel = utworzBazeHasel();
    int ukonczoneRundy = 0;

    for (int nrRundy = 1; nrRundy <= liczbaRund; nrRundy++) {
        Haslo hasloRundy = wylosujHaslo(bazaHasel, generator);
        if (hasloRundy.tekst.empty()) {
            cout << "Brak kolejnych hasel w bazie.\n";
            break;
        }
        cout << "\n========== RUNDA " << nrRundy << " / " << liczbaRund << " ==========\n";
        wyswietlWyniki(gracze);
        // Kazda kolejna runde zaczyna nastepny gracz; punkty zostaja w wektorze.
        int pierwszyGracz = (nrRundy - 1) % static_cast<int>(gracze.size());
        if (!rozegrajRunde(gracze, hasloRundy, pierwszyGracz, generator)) {
            break;
        }
        ukonczoneRundy++;
        cout << "Koniec rundy " << nrRundy << ".\n";
        wyswietlWyniki(gracze);
    }

    cout << "\n========== KONIEC GRY ==========\n";
    cout << "Ukonczono " << ukonczoneRundy << " z " << liczbaRund << " rund.\n";
    wyswietlWyniki(gracze);
    wyswietlZwyciezcow(gracze, ukonczoneRundy == liczbaRund);
    return 0;
}
