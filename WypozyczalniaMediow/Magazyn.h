#ifndef MAGAZYN_H
#define MAGAZYN_H

#include <vector>
#include <memory>
#include <string>
#include "Medium.h"
#include "MediaBiblioteka.h"

// Klasa zarz¹dzaj¹ca trwa³oœci¹ danych (pliki)
class Magazyn {
    std::string nazwaPliku;
    std::vector<std::shared_ptr<Medium>> zasoby;

public:
    Magazyn(std::string plik);

    // Wczytuje dane z pliku przy starcie
    void zaladujDane();

    // Zapisuje aktualny stan do pliku (nadpisuje)
    void zapiszDane();

    // Dodaje nowe medium do pamiêci i pliku
    void dodajMedium(std::shared_ptr<Medium> m);

    // Zwraca wskaŸnik do medium o danym ID lub nullptr
    std::shared_ptr<Medium> znajdzMedium(std::string id);

    // Zwraca wszystkie zasoby (do wyœwietlenia listy)
    const std::vector<std::shared_ptr<Medium>>& getZasoby() const;
};

#endif