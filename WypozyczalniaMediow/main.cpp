#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <string>
#include <cstdlib>
#include <sstream>
#include "MediaBiblioteka.h"
#include "Magazyn.h"
#include "Klient.h"
#include "Testy.h"

using namespace std;

vector<shared_ptr<Klient>> sesjaKlientow;

// Pomocnicza funkcja do czyszczenia bufora wejsciowego
void wyczyscBufor() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void czyscEkran() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

shared_ptr<Klient> znajdzLubStworzKlienta(string id) {
    for (auto& k : sesjaKlientow) if (k->getId() == id) return k;
    string im, naz;
    cout << "\n>> Rejestracja klienta [" << id << "]\nImie: "; cin >> im;
    cout << "Nazwisko: "; cin >> naz;
    auto nowy = make_shared<Klient>(id, im, naz, "000", "Adres");
    sesjaKlientow.push_back(nowy);
    return nowy;
}

int main() {
    Magazyn magazyn("magazyn.txt");
    magazyn.zaladujDane();

    czyscEkran();
    string ostatniaOperacja;

    if (uruchomTesty()) {
        ostatniaOperacja = "STATUS: System zweryfikowany. Wszystkie testy OK.";
    }
    else {
        ostatniaOperacja = "!!! Testy wykryly bledy w klasach mediow !!!";
    }

    cout << "\nNacisnij Enter, aby wejsc do menu...";
    wyczyscBufor();
    cin.get();

    int wybor = -1;
    do {
        czyscEkran();
        cout << "======================================================================" << endl;
        cout << "                         OSTATNIA OPERACJA" << endl;
        cout << "======================================================================" << endl;
        cout << ostatniaOperacja << endl;
        cout << "======================================================================" << endl;
        cout << "1. Magazyn | 2. Dodaj | 3. Wypozycz | 4. Zwroc | 0. Wyjscie" << endl;
        cout << "Wybor: ";

        if (!(cin >> wybor)) {
            cin.clear();
            wyczyscBufor();
            ostatniaOperacja = "Blad: Wprowadz liczbe!";
            continue;
        }

        stringstream ss;
        switch (wybor) {
        case 1: {
            ss << "--- ZASOBY MAGAZYNU ---" << endl;
            for (auto& m : magazyn.getZasoby()) ss << m->getInfo() << endl;
            ostatniaOperacja = ss.str();
            break;
        }
        case 2: {
            int typM;
            cout << "\nTyp: 1.Ksiazka, 2.Film, 3.Muzyka, 4.Gra: "; cin >> typM;

            string id;
            cout << "ID: "; cin >> id;

            //weryfikacja unikalnosci id
            if (magazyn.znajdzMedium(id) != nullptr) {
                ostatniaOperacja = "BLAD: Obiekt o ID [" + id + "] juz istnieje w magazynie!";
                break;
            }

            string tyt;
            int r, s; double c;

            cout << "Tytul: "; wyczyscBufor(); getline(cin, tyt);
            cout << "Rok: "; cin >> r;
            cout << "Cena: "; cin >> c;
            cout << "Stan: "; cin >> s;

            shared_ptr<Medium> nowe = nullptr;

            if (typM == 1) {
                string aut; int str, opr;
                cout << "Autor: "; wyczyscBufor(); getline(cin, aut);
                cout << "Strony: "; cin >> str;
                cout << "Oprawa (0-Twarda, 1-Miekka): "; cin >> opr;
                nowe = make_shared<KsiazkaFizyczna>(id, tyt, r, 0, c, s, "Regal A", aut, str, (TypOprawy)opr);
            }
            else if (typM == 2) {
                string rez; int nV;
                cout << "Rezyser: "; wyczyscBufor(); getline(cin, rez);
                cout << "Nosnik (0-DVD, 1-BluRay, 2-VHS): "; cin >> nV;
                nowe = make_shared<FilmFizyczny>(id, tyt, r, 0, c, s, "Regal B", rez, (NosnikWideo)nV);
            }
            else if (typM == 3) {
                string art; int nA;
                cout << "Artysta: "; wyczyscBufor(); getline(cin, art);
                cout << "Nosnik (0-CD, 1-Winyl, 2-Kaseta): "; cin >> nA;
                nowe = make_shared<MuzykaFizyczna>(id, tyt, r, 0, c, s, "Regal C", art, (NosnikAudio)nA);
            }
            else if (typM == 4) {
                string std; int pG;
                cout << "Studio: "; wyczyscBufor(); getline(cin, std);
                cout << "Platforma (0-PC, 1-PS5, 2-Xbox, 3-Switch): "; cin >> pG;
                nowe = make_shared<GraFizyczna>(id, tyt, r, 0, c, s, "Regal D", std, (PlatformaGry)pG);
            }

            if (nowe) {
                magazyn.dodajMedium(nowe);
                magazyn.zapiszDane();
                ostatniaOperacja = "POMYSLNIE DODANO: " + tyt + " (ID: " + id + ")";
            }
            else {
                ostatniaOperacja = "BLAD: Niepoprawny typ.";
            }
            break;
        }
        case 3: {
            string idM, idK;
            cout << "ID Medium: "; cin >> idM;
            cout << "ID Klienta: "; cin >> idK;
            auto m = magazyn.znajdzMedium(idM);
            if (m) {
                auto fiz = dynamic_pointer_cast<MediumFizyczne>(m);
                if (fiz && fiz->getStan() <= 0) ss << "BLAD: Brak sztuk na stanie!";
                else {
                    znajdzLubStworzKlienta(idK)->wypozycz(m);
                    if (fiz) { fiz->zmienStanMagazynowy(-1); magazyn.zapiszDane(); }
                    ss << "SUKCES: Wypozyczono " << m->getTytul();
                }
            }
            else ss << "BLAD: Nie znaleziono ID.";
            ostatniaOperacja = ss.str();
            break;
        }
        case 4: {
            string idM, idC;
            cout << "ID Medium do zwrotu: "; cin >> idM;
            cout << "ID Klienta: "; cin >> idC;
            bool ok = false;
            for (auto& k : sesjaKlientow) {
                if (k->getId() == idC) {
                    for (auto& w : k->getHistoriaWypozyczen()) {
                        if (w->getMedium()->getId() == idM && w->czyLicencjaAktywna()) {
                            w->zarejestrujZwrot();
                            auto m = magazyn.znajdzMedium(idM);
                            if (auto f = dynamic_pointer_cast<MediumFizyczne>(m)) {
                                f->zmienStanMagazynowy(1);
                                magazyn.zapiszDane();
                            }
                            ok = true; break;
                        }
                    }
                }
            }
            ostatniaOperacja = ok ? "Zwrot przyty pomyœlnie." : "Blad: Nie znaleziono wypozyczenia.";
            break;
        }
        }
    } while (wybor != 0);

    return 0;
}