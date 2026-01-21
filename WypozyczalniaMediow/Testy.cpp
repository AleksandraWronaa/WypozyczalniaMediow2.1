#include "Testy.h"
#include "MediaBiblioteka.h"
#include "Wypozyczenie.h"
#include <iostream>
#include <memory>

using namespace std;

bool uruchomTesty() {
    bool status = true;
    cout << "--- URUCHAMIANIE TESTOW INTEGRALNOSCI ---" << endl;

    // Test 1: Film Fizyczny i Nosnik
    try {
        auto film = make_shared<FilmFizyczny>("T1", "Incepcja", 2010, 12, 10.0, 5, "A1", "Nolan", NosnikWideo::BLURAY);
        if (film->getNosnik() != NosnikWideo::BLURAY) {
            cout << "[FAIL] Blad nosnika w obiekcie FilmFizyczny!" << endl;
            status = false;
        }
        else {
            cout << "[OK] Test konstruktora filmu (BluRay) pomyœlny." << endl;
        }
    }
    catch (...) {
        cout << "[FAIL] Wyjatek przy tworzeniu obiektu FilmFizyczny!" << endl;
        status = false;
    }

    // Test 2: Gra Fizyczna i Platforma
    try {
        auto gra = make_shared<GraFizyczna>("T2", "Mario", 2023, 3, 15.0, 10, "B2", "Nintendo", PlatformaGry::SWITCH);
        if (gra->getPlatforma() != PlatformaGry::SWITCH) {
            cout << "[FAIL] Blad platformy w obiekcie GraFizyczna!" << endl;
            status = false;
        }
        else {
            cout << "[OK] Test konstruktora gry (Switch) pomyœlny." << endl;
        }
    }
    catch (...) {
        cout << "[FAIL] Wyjatek przy tworzeniu obiektu GraFizyczna!" << endl;
        status = false;
    }

    // Test 3: Logika wypozyczenia i zwrotu
    try {
        auto ksiazka = make_shared<KsiazkaFizyczna>("T3", "Lalka", 1890, 0, 5.0, 1, "C1", "Prus", 600, TypOprawy::TWARDA);
        auto wyp = make_shared<Wypozyczenie>("W1", ksiazka);

        wyp->zarejestrujZwrot();
        if (wyp->czyLicencjaAktywna()) {
            cout << "[FAIL] Licencja wciaz aktywna po zwrocie!" << endl;
            status = false;
        }
        else {
            cout << "[OK] Test logiki wypozyczenia/zwrotu pomyœlny." << endl;
        }
    }
    catch (...) {
        cout << "[FAIL] Wyjatek w logice wypozyczen!" << endl;
        status = false;
    }

    if (status) cout << "--- WSZYSTKIE TESTY ZAKONCZONE SUKCESEM ---" << endl;
    else cout << "--- TESTY WYKRYLY BLEDY W SYSTEMIE ---" << endl;

    return status;
}