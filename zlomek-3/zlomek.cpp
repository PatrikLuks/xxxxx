//
// Trida zlomek - implementace
//

#include "zlomek.h"
#include <cstdlib>

// getter pro citatel
int zlomek::getCitatel() const {
    return this->citatel;
}

// getter pro jmenovatel
int zlomek::getJmenovatel() const {
    return this->jmenovatel;
}

// setter pro citatel
void zlomek::setCitatel(int citatel) {
    this->citatel = citatel;
}

// setter pro jmenovatel, jmenovatel nesmi byt 0
bool zlomek::setJmenovatel(int jmenovatel) {
    if (jmenovatel == 0) {
        return false;
    }
    this->jmenovatel = jmenovatel;
    return true;
}

// nastaveni zlomku jako celku
bool zlomek::setZlomek(int citatel, int jmenovatel) {
    if (setJmenovatel(jmenovatel)) {
        setCitatel(citatel);
        return true;
    }
    return false;
}

// konstruktor bez parametru - nastavi zlomek na 1/1
zlomek::zlomek() : citatel(1), jmenovatel(1) {

}

// konstruktor s parametry - pokud jsou neplatne, nastavi 1/1
zlomek::zlomek(int citatel, int jmenovatel) {
    if (!setZlomek(citatel, jmenovatel)) {
        setZlomek(1, 1);
    }
}

// kopirovaci konstruktor
zlomek::zlomek(const zlomek &z) : citatel(z.citatel), jmenovatel(z.jmenovatel) {

}

// destruktor
zlomek::~zlomek() {

}

// prevod zlomku na desetinne cislo
double zlomek::desetinne() const {
    return (double) this->citatel / (double) this->jmenovatel;
}

// prevraceni zlomku - vymena citatele a jmenovatele
void zlomek::prevraceni() {
    if (citatel == 0) {
        return;
    }
    vymena(citatel, jmenovatel);
}

// privatni metoda pro vymenu hodnot dvou promennych
void zlomek::vymena(int &a, int &b) {
    int tmp = a;
    a = b;
    b = tmp;
}

// kraceni zlomku - vraci true pokud doslo ke zkraceni
bool zlomek::kraceni() {
    int delitel = gcd(abs(citatel), abs(jmenovatel));
    if (delitel <= 1) {
        return false;
    }
    this->citatel /= delitel;
    this->jmenovatel /= delitel;
    return true;
}

// pretizeni operatoru << pro vypis zlomku ve formatu citatel/jmenovatel vcetne znamenka
std::ostream &operator<<(std::ostream &os, const zlomek &z) {
    os << ((z.citatel < 0 && z.jmenovatel > 0) || (z.citatel > 0 && z.jmenovatel < 0) ? "-" : "")
       << abs(z.citatel) << "/" << abs(z.jmenovatel);
    return os;
}

// privatni metoda pro vypocet nejvetsiho spolecneho delitele (rekurzivne)
unsigned int zlomek::gcd(int u, int w) const {
    return w == 0 ? u : gcd(w, u % w);
}
