//
// Trida Soustavy - hlavickovy soubor
//

#ifndef SOUSTAVY_H
#define SOUSTAVY_H

#include <string>
#include <ostream>

using std::string;
using std::ostream;

class Soustavy {
private:
    unsigned int cislo;
    bool platnostSoustavy(int soustava) const;
    bool platnostCisla(string cislo, int soustava);
    unsigned int prevodDesitkova(string cislo, int soustava) const;
    string prevodZpet(unsigned int desitkova, int soustava) const;

public:
    Soustavy();
    Soustavy(string cislo, int soustava);
    Soustavy(const Soustavy &);
    ~Soustavy();

    string getCislo(int soustava) const;
    bool nastavCislo(string cislo, int soustava);

    friend std::ostream & operator << (ostream &, const Soustavy &);
};

#endif //SOUSTAVY_H
