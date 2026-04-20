#include <iostream>
#include <limits>
#include "Soustavy.h"

using std::cout, std::cin, std::endl;

bool vycistiBuffer() {
    if (cin.fail() || cin.peek() != '\n') {
        cout << "Chybny vstup, zadejte znovu." << endl;
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }
    return false;
}

int vstupCisla(string text, int min = 0, int max = 1) {
    int cislo;
    do {
        std::cout << text << " (" << min << "-" << max << "): ";
        std::cin >> cislo;

        if (vycistiBuffer()) {
            cislo = -1;
        }
        if (!(cislo >= min && cislo <= max)) {
            cout << "Cislo musi byt v intervalu " << min << " az " << max << "." << endl;
        }
    } while (!(cislo >= min && cislo <= max));
    return cislo;
}

string vstupStringCisla() {
    string cislo;
    cout << "Zadejte cislo: ";
    cin.get();
    std::getline(cin, cislo);
    return cislo;
}

int main() {
    Soustavy s1;
    Soustavy s2("1101", 2);
    Soustavy s3("ABCD", 16);
    Soustavy s4(s2);
    int soustava;
    string cislo;

    cout << "Objekt vytvoreny vychozim konstruktorem" << endl;
    cout << "-------------------------------------------" << endl;
    cout << s1 << endl;

    cout << "Objekt vytvoreny konstruktorem s parametrem" << endl;
    cout << "-------------------------------------------" << endl;
    cout << s2 << endl;

    cout << "Objekt vytvoreny kopirovacim konstruktorem" << endl;
    cout << "-------------------------------------------" << endl;
    cout << s4 << endl;
    do {
        soustava = vstupCisla("Zadej soustavu", 2, 16);
        cislo = vstupStringCisla();

        if (s1.nastavCislo(cislo, soustava)) {
            cout << s1 << endl;
        } else {
            cout << "Chybne zadane cislo." << endl;
        }
    } while (vstupCisla("Pro pokracovani stiskni"));
    return 0;
}