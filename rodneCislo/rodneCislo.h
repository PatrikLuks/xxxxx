//
// Trida rodneCislo - hlavickovy soubor
//

#ifndef RODNE_CISLO_RODNECISLO_H
#define RODNE_CISLO_RODNECISLO_H

#include <string>
#include <ostream>

using std::string;
using std::ostream;

const string DEFAULT_RC = "5451010015";

class rodneCislo {
public:
    rodneCislo();
    ~rodneCislo();
    rodneCislo(string rc);
    rodneCislo(const rodneCislo&);
    string getRC() const;
    bool setRC(string rc);
    bool pohlavi() const;
    int vek() const;
    friend ostream & operator << (ostream&, const rodneCislo&);

private:
    string rc;
    static bool validace(string rc);
    int rok() const;
    int mesic() const;
    int den() const;
};

#endif //RODNE_CISLO_RODNECISLO_H
