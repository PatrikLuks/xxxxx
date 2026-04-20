//
// Trida rodneCislo - implementace
//

#include "rodneCislo.h"
#include <ctime>

// konstruktor bez parametru - nastavi vychozi rodne cislo
rodneCislo::rodneCislo() {
    this->rc = DEFAULT_RC;
}

// destruktor
rodneCislo::~rodneCislo() {

}

// getter pro rodne cislo
string rodneCislo::getRC() const {
    return this->rc;
}

// kopirovaci konstruktor
rodneCislo::rodneCislo(const rodneCislo &r) {
    this->rc = r.getRC();
}

// validace rodneho cisla
// rodne cislo musi mit 10 cislic
// zbytek po deleni prvnich 9 cislic cislem 11 se musi rovnat posledni cislici
// pokud je zbytek 10, posledni cislice musi byt 0
bool rodneCislo::validace(string rc) {
    if (rc.length() != 10) {
        return false;
    }
    for (int i = 0; i < rc.length(); ++i) {
        if (rc[i] < '0' || rc[i] > '9') {
            return false;
        }
    }
    int zbytek = std::stoi(rc.substr(0, 9)) % 11;
    if (zbytek == std::stoi(rc.substr(9, 1))) {
        return true;
    } else if (zbytek == 10 && std::stoi(rc.substr(9, 1)) == 0) {
        return true;
    }
    return false;
}

// setter pro rodne cislo - nastavi pouze pokud je platne
bool rodneCislo::setRC(string rc) {
    if (validace(rc)) {
        this->rc = rc;
        return true;
    }
    return false;
}

// konstruktor s parametrem - pokud je neplatne, nastavi vychozi
rodneCislo::rodneCislo(string rc) {
    if (!setRC(rc)) {
        this->rc = DEFAULT_RC;
    }
}

// privatni metoda pro ziskani dne narozeni
int rodneCislo::den() const {
    return std::stoi(rc.substr(4, 2));
}

// privatni metoda pro ziskani roku narozeni
// osoby narozene po 1. 1. 1954
int rodneCislo::rok() const {
    int r = std::stoi(rc.substr(0, 2));
    return r >= 54 ? r + 1900 : r + 2000;
}

// privatni metoda pro ziskani mesice narozeni
// u zen je mesic zvysen o 50
int rodneCislo::mesic() const {
    int m = std::stoi(rc.substr(2, 2));
    return m > 12 ? m - 50 : m;
}

// zjisteni pohlavi - true = zena, false = muz
bool rodneCislo::pohlavi() const {
    int m = std::stoi(rc.substr(2, 2));
    if (m > 50) {
        return true;
    } else {
        return false;
    }
}

// vypocet aktualniho veku na zaklade systemoveho data
int rodneCislo::vek() const {
    time_t rawtime;
    struct tm *timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    int s_rok = timeinfo->tm_year + 1900;
    int s_mesic = timeinfo->tm_mon + 1;
    int s_den = timeinfo->tm_mday;
    int v = s_rok - this->rok();
    if (s_mesic < this->mesic() || (s_mesic == this->mesic() && s_den < this->den())) {
        v--;
    }
    return v;
}

// pretizeni operatoru << pro vypis rodneho cisla
ostream &operator<<(ostream &os, const rodneCislo &r) {
    os << "Rodne cislo: " << r.rc << std::endl;
    os << "Narozen: " << r.den() << ". " << r.mesic() << ". " << r.rok() << std::endl;
    os << "Pohlavi: " << (r.pohlavi() ? "zena" : "muz") << std::endl;
    os << "Vek: " << r.vek();
    return os;
}
