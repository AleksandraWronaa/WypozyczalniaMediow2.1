#include "Magazyn.h"
#include <fstream>
#include <sstream>

using namespace std;

Magazyn::Magazyn(string plik) : nazwaPliku(plik) {}

void Magazyn::zaladujDane() {
    zasoby.clear();
    ifstream plik(nazwaPliku);
    if (!plik.is_open()) return;

    string linia;
    while (getline(plik, linia)) {
        stringstream ss(linia);
        string seg;
        vector<string> d;
        while (getline(ss, seg, ';')) d.push_back(seg);

        if (d.size() < 7) continue;

        try {
            if (d[0] == "K") {
                TypOprawy op = (stoi(d[8]) == 0) ? TypOprawy::TWARDA : TypOprawy::MIEKKA;
                zasoby.push_back(make_shared<KsiazkaFizyczna>(d[1], d[2], stoi(d[3]), 0, stod(d[4]), stoi(d[5]), "Mag", d[6], stoi(d[7]), op));
            }
            else if (d[0] == "F") {
                // Dodajemy domyœlny NosnikWideo (np. DVD = 0)
                zasoby.push_back(make_shared<FilmFizyczny>(d[1], d[2], stoi(d[3]), 0, stod(d[4]), stoi(d[5]), "Mag", d[6], NosnikWideo::DVD));
            }
            else if (d[0] == "M") {
                // Dodajemy domyœlny NosnikAudio (np. CD = 0)
                zasoby.push_back(make_shared<MuzykaFizyczna>(d[1], d[2], stoi(d[3]), 0, stod(d[4]), stoi(d[5]), "Mag", d[6], NosnikAudio::CD));
            }
            else if (d[0] == "G") {
                // Dodajemy domyœln¹ PlatformaGry (np. PC = 0)
                zasoby.push_back(make_shared<GraFizyczna>(d[1], d[2], stoi(d[3]), 0, stod(d[4]), stoi(d[5]), "Mag", d[6], PlatformaGry::PC));
            }
        }
        catch (...) { continue; }
    }
    plik.close();
}

void Magazyn::zapiszDane() {
    ofstream plik(nazwaPliku);
    for (const auto& m : zasoby) {
        if (auto k = dynamic_pointer_cast<KsiazkaFizyczna>(m)) {
            plik << "K;" << k->getId() << ";" << k->getTytul() << ";" << k->getRok() << ";" << k->getCena() << ";" << k->getStan() << ";" << k->getAutor() << ";" << k->getStrony() << ";" << (int)k->getOprawa() << endl;
        }
        else if (auto f = dynamic_pointer_cast<FilmFizyczny>(m)) {
            plik << "F;" << f->getId() << ";" << f->getTytul() << ";" << f->getRok() << ";" << f->getCena() << ";" << f->getStan() << ";" << f->getRezyser() << ";" << (int)f->getNosnik() << endl;
        }
        else if (auto mz = dynamic_pointer_cast<MuzykaFizyczna>(m)) {
            plik << "M;" << mz->getId() << ";" << mz->getTytul() << ";" << mz->getRok() << ";" << mz->getCena() << ";" << mz->getStan() << ";" << mz->getArtysta() << ";" << (int)mz->getNosnik() << endl;
        }
        else if (auto g = dynamic_pointer_cast<GraFizyczna>(m)) {
            plik << "G;" << g->getId() << ";" << g->getTytul() << ";" << g->getRok() << ";" << g->getCena() << ";" << g->getStan() << ";" << g->getStudio() << ";" << (int)g->getPlatforma() << endl;
        }
    }
}

void Magazyn::dodajMedium(shared_ptr<Medium> m) { zasoby.push_back(m); }
shared_ptr<Medium> Magazyn::znajdzMedium(string id) {
    for (auto& m : zasoby) if (m->getId() == id) return m;
    return nullptr;
}
const vector<shared_ptr<Medium>>& Magazyn::getZasoby() const { return zasoby; }