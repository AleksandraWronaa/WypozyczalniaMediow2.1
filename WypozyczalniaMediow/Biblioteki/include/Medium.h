#ifndef MEDIUM_H
#define MEDIUM_H

#include <string>

class Medium {
protected:
    std::string id;
    std::string tytul;
    int rokWydania;
    int limitWieku;
    double cenaWypozyczenia;

public:
    Medium(std::string id, std::string tytul, int rok, int wiek, double cena);

    virtual ~Medium() {}

    std::string getId() const { return id; }
    std::string getTytul() const { return tytul; }
    double getCena() const { return cenaWypozyczenia; }
    int getRok() const { return rokWydania; }

    virtual std::string getInfo() const = 0;
    virtual bool isVirtual() const = 0;
};

#endif