#ifndef KLIENT_H
#define KLIENT_H

#include <string>
#include <vector>
#include <memory>
#include "Wypozyczenie.h"
#include "Medium.h"

class Klient {
    std::string id; // UUID
    std::string imie;
    std::string nazwisko;
    std::string numerTelefonu;
    std::string adresZamieszkania;


    std::vector<std::shared_ptr<Wypozyczenie>> historiaWypozyczen;

public:
    Klient(std::string id, std::string im, std::string naz, std::string tel, std::string adr);

    // Zwraca listê
    std::vector<std::shared_ptr<Wypozyczenie>> getHistoriaWypozyczen();

    std::string getId() const { return id; }


    void wypozycz(std::shared_ptr<Medium> medium);

    // Helper do wyœwietlania w konsoli
    void pokazStanKonta();
};

#endif