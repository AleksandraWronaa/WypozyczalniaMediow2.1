#ifndef MEDIABIBLIOTEKA_H
#define MEDIABIBLIOTEKA_H

#include "MediumTypy.h"
#include <string>

enum class TypOprawy { TWARDA = 0, MIEKKA = 1 };
enum class NosnikWideo { DVD = 0, BLURAY = 1, VHS = 2 };
enum class NosnikAudio { CD = 0, WINYL = 1, KASETA = 2 };
enum class PlatformaGry { PC = 0, PS5 = 1, XBOX = 2, SWITCH = 3 };

//FIZYCZNE
class KsiazkaFizyczna : public MediumFizyczne {
    std::string autor;
    int strony;
    TypOprawy oprawa;
public:
    KsiazkaFizyczna(std::string id, std::string tyt, int r, int w, double c, int s, std::string l, std::string aut, int str, TypOprawy opr);
    std::string getInfo() const override;
    std::string getAutor() const { return autor; }
    int getStrony() const { return strony; }
    TypOprawy getOprawa() const { return oprawa; }
};

class FilmFizyczny : public MediumFizyczne {
    std::string rezyser;
    NosnikWideo nosnik;
public:
    FilmFizyczny(std::string id, std::string tyt, int r, int w, double c, int s, std::string l, std::string rez, NosnikWideo n);
    std::string getInfo() const override;
    std::string getRezyser() const { return rezyser; }
    NosnikWideo getNosnik() const { return nosnik; }
};

class MuzykaFizyczna : public MediumFizyczne {
    std::string artysta;
    NosnikAudio nosnik;
public:
    MuzykaFizyczna(std::string id, std::string tyt, int r, int w, double c, int s, std::string l, std::string art, NosnikAudio n);
    std::string getInfo() const override;
    std::string getArtysta() const { return artysta; }
    NosnikAudio getNosnik() const { return nosnik; }
};

class GraFizyczna : public MediumFizyczne {
    std::string studio;
    PlatformaGry platforma;
public:
    GraFizyczna(std::string id, std::string tyt, int r, int w, double c, int s, std::string l, std::string std, PlatformaGry p);
    std::string getInfo() const override;
    std::string getStudio() const { return studio; }
    PlatformaGry getPlatforma() const { return platforma; }
};

//WIRTUALNE
class KsiazkaWirtualna : public MediumWirtualne {
    std::string autor;
    int liczbaStron;
    bool czyKindleObslugiwany;
public:
    KsiazkaWirtualna(std::string id, std::string tytul, int rok, int wiek, double cena, double rozmiar, std::string url, std::string format, std::string autor, int strony, bool kindle);
    std::string getInfo() const override;
};

class FilmWirtualny : public MediumWirtualne {
    std::string rezyser;
    int czasTrwaniaMin;
    std::string jakosc;
public:
    FilmWirtualny(std::string id, std::string tytul, int rok, int wiek, double cena, double rozmiar, std::string url, std::string format, std::string rezyser, int czas, std::string jakosc);
    std::string getInfo() const override;
};

class MuzykaWirtualna : public MediumWirtualne {
    std::string artysta;
    int bitrate;
public:
    MuzykaWirtualna(std::string id, std::string tytul, int rok, int wiek, double cena, double rozmiar, std::string url, std::string format, std::string artysta, int bitrate);
    std::string getInfo() const override;
};

class GraWirtualna : public MediumWirtualne {
    std::string studio;
    std::string wymaganiaSprzetowe;
public:
    GraWirtualna(std::string id, std::string tytul, int rok, int wiek, double cena, double rozmiar, std::string url, std::string format, std::string studio, std::string wymagania);
    std::string getInfo() const override;
};

#endif