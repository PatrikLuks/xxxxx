//
// Trida Soustavy - implementace
//

#include "Soustavy.h"
#include <cmath>
#include <algorithm>

// retezec platnych cifer pro soustavy 2-16
string cifry = "0123456789ABCDEF";

// konstruktor bez parametru - nastavi cislo na 0
Soustavy::Soustavy() : cislo(0) {

}

// overeni platnosti ciselne soustavy (2-16)
bool Soustavy::platnostSoustavy(int soustava) const {
    return soustava >= 2 && soustava <= 16;
}

// overeni platnosti cisla v dane ciselne soustave
bool Soustavy::platnostCisla(string cislo, int soustava) {
    if (!platnostSoustavy(soustava)) {
        return false;
    }
    // kontrola platnosti cifer v soustave
    for (int i = 0; i < cislo.length(); ++i) {
        std::size_t found = cifry.find(cislo[i]);
        if (found == std::string::npos || found >= soustava) {
            return false;
        }
    }
    return true;
}

// prevod cisla z dane soustavy do desitkove soustavy
unsigned int Soustavy::prevodDesitkova(string cislo, int soustava) const {
    unsigned int desitkova = 0;
    for (int i = 0; i < cislo.length(); ++i) {
        desitkova += cifry.find(cislo[i]) * (unsigned int) pow(soustava, cislo.length() - i - 1);
    }
    return desitkova;
}

// nastaveni cisla v dane soustave
bool Soustavy::nastavCislo(string cislo, int soustava) {
    if (platnostCisla(cislo, soustava)) {
        this->cislo = prevodDesitkova(cislo, soustava);
        return true;
    }
    return false;
}

// konstruktor s parametry - cislo a soustava
// pokud jsou neplatne, nastavi cislo na 0
Soustavy::Soustavy(string cislo, int soustava) : cislo(0) {
    nastavCislo(cislo, soustava);
}

// destruktor
Soustavy::~Soustavy() {

}

// prevod cisla z desitkove soustavy do dane soustavy
string Soustavy::prevodZpet(unsigned int desitkova, int soustava) const {
    string zbytek = desitkova == 0 ? "0" : "";
    while (desitkova != 0) {
        zbytek += cifry[desitkova % soustava];
        desitkova /= soustava;
    }
    std::reverse(zbytek.begin(), zbytek.end());
    return zbytek;
}

// ziskani cisla v dane soustave jako retezec
string Soustavy::getCislo(int soustava) const {
    if (platnostSoustavy(soustava)) {
        return prevodZpet(this->cislo, soustava);
    }
    return "0";
}

// kopirovaci konstruktor
Soustavy::Soustavy(const Soustavy &s) {
    this->cislo = s.cislo;
}

// pretizeni operatoru << pro vypis cisla ve dvojkove, desitkove, sestnactkove a osmickove soustave
std::ostream &operator<<(ostream &os, const Soustavy &s) {
    os << "Cislo v dvojkove soustave: " << s.getCislo(2) << std::endl;
    os << "Cislo v desitkove soustave: " << s.getCislo(10) << std::endl;
    os << "Cislo v sestnactkove soustave: " << s.getCislo(16) << std::endl;
    os << "Cislo v osmickove soustave: " << s.getCislo(8);
    return os;
}
