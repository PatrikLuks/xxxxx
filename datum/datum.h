//
// Trida datum - hlavickovy soubor
//

#ifndef DATUM_H
#define DATUM_H

#include <ostream>

const int MIN_ROK = 1970;
const int MAX_ROK = 2100;

class datum {
public:
    datum();
    datum(int den, int mesic, int rok);
    datum(const datum& other);
    ~datum();
    int getDen() const;
    int getMesic() const;
    int getRok() const;
    bool setDatum(int den, int mesic, int rok);
    int pocetDni() const;
    int denVTydnu() const;
    friend std::ostream& operator << (std::ostream &os, const datum &d);

private:
    int den, mesic, rok;
    static bool jeValid(int den, int mesic, int rok);
    static bool jePrestupny(int rok);
    static int pocetDniVMesici(int mesic, int rok);
    void systemDatum();
};

#endif //DATUM_H
