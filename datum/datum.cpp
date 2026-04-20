//
// Trida datum - implementace
//

#include "datum.h"
#include <ctime>

// konstruktor bez parametru - nastavi systemove datum
datum::datum() {
    systemDatum();
}

// privatni metoda pro ziskani systemoveho data
void datum::systemDatum() {
    time_t timestamp = time(&timestamp);
    struct tm *datetime = localtime(&timestamp);
    rok = datetime->tm_year + 1900;
    mesic = datetime->tm_mon + 1;
    den = datetime->tm_mday;
}

// konstruktor s parametry den, mesic, rok
// pokud je datum neplatne, nastavi systemove datum
datum::datum(int den, int mesic, int rok) {
    if (jeValid(den, mesic, rok)) {
        this->den = den;
        this->mesic = mesic;
        this->rok = rok;
    } else {
        systemDatum();
    }
}

// kopirovaci konstruktor
datum::datum(const datum &other) {
    this->den = other.den;
    this->mesic = other.mesic;
    this->rok = other.rok;
}

// destruktor
datum::~datum() {

}

// getter pro den
int datum::getDen() const {
    return den;
}

// getter pro mesic
int datum::getMesic() const {
    return mesic;
}

// getter pro rok
int datum::getRok() const {
    return rok;
}

// nastaveni platneho data
bool datum::setDatum(int den, int mesic, int rok) {
    if (jeValid(den, mesic, rok)) {
        this->den = den;
        this->mesic = mesic;
        this->rok = rok;
        return true;
    }
    return false;
}

// vypocet poctu dni od 1. 1. 1970
int datum::pocetDni() const {
    int total_days = 0;

    for (int i = MIN_ROK; i < rok; ++i) {
        total_days += jePrestupny(i) ? 366 : 365;
    }

    for (int i = 1; i < mesic; ++i) {
        total_days += pocetDniVMesici(i, rok);
    }

    total_days += den;

    return total_days;
}

// den v tydnu (1. 1. 1970 byl ctvrtek)
// 0 = nedele, 1 = pondeli, ..., 6 = sobota
int datum::denVTydnu() const {
    int day = pocetDni();
    return (day + 3) % 7;
}

// pretizeni operatoru << pro vypis data
std::ostream &operator<<(std::ostream &os, const datum &d) {
    os << d.den << ". " << d.mesic << ". " << d.rok;
    os << ", pocet dni 1. 1. " << MIN_ROK << " je " << d.pocetDni();
    os << ", den v tydnu je " << d.denVTydnu() << ".";
    return os;
}

// overeni platnosti data
bool datum::jeValid(int den, int mesic, int rok) {
    if (rok < MIN_ROK || rok > MAX_ROK) return false;
    if (mesic < 1 || mesic > 12) return false;
    if (den < 1 || den > pocetDniVMesici(mesic, rok)) return false;
    return true;
}

// zjisteni prestupneho roku
// prestupne roky jsou delitelne 4, staleti prestupna nejsou krome staleti delitelnych 400
bool datum::jePrestupny(int rok) {
    return rok % 4 == 0 && (rok % 400 == 0 || rok % 100 != 0);
}

// pocet dni v konkretnim mesici
int datum::pocetDniVMesici(int mesic, int rok) {
    int month[] = {31, 28, 31, 30, 31, 30,
                   31, 31, 30, 31, 30, 31};
    if (jePrestupny(rok)) {
        month[1] = 29;
    }
    return month[mesic - 1];
}
