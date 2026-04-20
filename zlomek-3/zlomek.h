//
// Trida zlomek - hlavickovy soubor
//

#ifndef ZLOMEK_ZLOMEK_H
#define ZLOMEK_ZLOMEK_H

#include <ostream>

class zlomek {
public:
    int getCitatel() const;
    int getJmenovatel() const;
    void setCitatel(int);
    bool setJmenovatel(int);
    bool setZlomek(int, int);
    zlomek();
    zlomek(int, int);
    zlomek(const zlomek&);
    ~zlomek();
    double desetinne() const;
    bool kraceni();
    void prevraceni();
    friend std::ostream& operator << (std::ostream&, const zlomek&);

private:
    int citatel;
    int jmenovatel;
    void vymena(int &, int &);
    unsigned int gcd(int, int) const;
};

#endif //ZLOMEK_ZLOMEK_H
