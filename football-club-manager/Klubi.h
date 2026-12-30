#ifndef KLUBI_H
#define KLUBI_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Funksione ndihmese per leximin nga tastiera (kodi eshte te Klubi.cpp)
int lexoNumer(const string& pyetja, int min, int max);
string lexoTekst(const string& pyetja);

// 1. KLASA STATISTIKA object nested

class Statistika {
public:
    int gola;
    int asistime;
    int ndeshje;

    // Konstruktori default pa parametra, fillon me zero
    Statistika() : gola(0), asistime(0), ndeshje(0) {}

    // Konstruktori me parametra per krijimin e objektit shpejt
    Statistika(int g, int a, int n) : gola(g), asistime(a), ndeshje(n) {}

    void lexo() {
        gola = lexoNumer("Gola: ", 0, 10000);
        asistime = lexoNumer("Asistime: ", 0, 10000);
        ndeshje = lexoNumer("Ndeshje: ", 0, 10000);
    }

    void printo() const {
        cout << "Gola: " << gola << " | Asistime: " << asistime << " | Ndeshje: " << ndeshje << endl;
    }
};


// 2. klasa abstrakte Personi, baze ose parent

// Ajo sherben si model per klasat
class Personi {
protected:
    string emri; // Protected ben qe te trashegohen
    int mosha;

public:
    // Konstruktori i klases baze per emrin dhe moshen
    Personi(string emri, int mosha) : emri(emri), mosha(mosha) {}

    // Destruktori virtual duhet per klasat abstrakte, per te shmangur memory leaks
    virtual ~Personi() {}

    // pure virtual func
    // ben qe cdo klase qe trashegon personin te kete funksion printo
    virtual void printo() const = 0;

    // Funksione getter
    string getEmri() const { return emri; }
    int getMosha() const { return mosha; }
};


// 3. trashegimia (INHERITANCE): lojtari child class

// Lojtari trashegon public gjithcka nga Personi: Lojtari ESHTE Person
class Lojtari : public Personi {
private:
    int numri;
    string pozicioni;

public:
    Statistika stats; // kompozicion nested

    // konstruktori i lojtarit qe therret konstruktorin e personit (qe eshte prind)
    Lojtari(string emri, int mosha, int numri, string pozicioni, Statistika stats)
        : Personi(emri, mosha), numri(numri), pozicioni(pozicioni), stats(stats) {
    }

    // polimorfizem, rishkrim apo override
    // zevendeson funksionin e klases prind
    void printo() const override {
        cout << "LOJTARI -> Emri: " << emri << " | Mosha: " << mosha
            << " | Nr: " << numri << " | Pozicioni: " << pozicioni << endl;
        cout << "   "; stats.printo();
    }

    int getNumri() const { return numri; }
    string getPozicioni() const { return pozicioni; }
};


// 4. trashegimia (INHERITANCE): trajneri child class apo i derivuar

class Trajneri : public Personi {
private:
    int eksperienca;

public:
    // Nese klubi nuk ka trajner, perdoret ky konstruktor pa parametra
    Trajneri() : Personi("Pa Trajner", 0), eksperienca(0) {}

    // konstruktori me parametra, fut te dhenat e trajnerit dhe prindit
    Trajneri(string emri, int mosha, int eksperienca)
        : Personi(emri, mosha), eksperienca(eksperienca) {
    }

    // polimorfizem, override per trajnerin
    void printo() const override {
        cout << "TRAJNERI -> Emri: " << emri << " | Mosha: " << mosha
            << " | Eksperienca: " << eksperienca << " vite" << endl;
    }

    int getEksperienca() const { return eksperienca; }
};


// 5. operator overloading, ndeshja

class Ndeshja {
public:
    string kundershtari;
    int golaNe;
    int golaKunder;

    Ndeshja() : kundershtari(""), golaNe(0), golaKunder(0) {}
    Ndeshja(string kund, int gNe, int gKu) : kundershtari(kund), golaNe(gNe), golaKunder(gKu) {}

    // operator overloading <<
    // Na lejon te printojme nje objekt ndeshjeje me cout
    friend ostream& operator<<(ostream& os, const Ndeshja& n) {
        os << "Ndeshja vs " << n.kundershtari << " | Rezultati: " << n.golaNe << " - " << n.golaKunder;
        return os;
    }
};


// 6. Klasa kryesore: KLUBI, menaxhuesi i sistemit

class Klubi {
private:
    string emriKlubit;
    vector<Lojtari> listaLojtareve; // vektori rritet vete, pa limit te caktuar
    vector<Ndeshja> listaNdeshjeve;
    Trajneri trajneri;

public:
    Klubi(string emri);

    // Deklarimi i opsioneve, kodi eshte te Klubi.cpp
    void vendosTrajner(const Trajneri& t);
    void shtoLojtar(const Lojtari& l);
    void shtoNdeshje(const Ndeshja& n);
    void shfaqLojtaret() const;
    void shfaqNdeshjet() const;
    void shfaqPermbledhjen() const;
    void shfaqTrajnerin() const;

    // per pune me file (File I/O)
    void ruajNeSkedar() const;
    void lexoNgaSkedari();
};

#endif
