#include "Klubi.h"
#include <cstdlib>
#include <fstream> // per pune me skedare (ifstream/ofstream)
#include <sstream>

// Lexon nje rresht nga tastiera. Nese hyrja mbyllet, mbyllet edhe programi
// (te dhenat ruhen pas cdo ndryshimi, prandaj nuk humbet asgje)
static string lexoRresht() {
    string rreshti;
    if (!getline(cin, rreshti)) {
        cout << endl;
        exit(0);
    }
    return rreshti;
}

// Pyet derisa perdoruesi te jape nje numer te plote mes min dhe max
int lexoNumer(const string& pyetja, int min, int max) {
    while (true) {
        cout << pyetja;
        istringstream rreshti(lexoRresht());
        int numri;
        string mbetja;
        if (rreshti >> numri && !(rreshti >> mbetja) && numri >= min && numri <= max) {
            return numri;
        }
        cout << "Shkruaj nje numer nga " << min << " deri ne " << max << ".\n";
    }
}

// Lexon gjithe rreshtin, qe te lejohen emra me hapesira
string lexoTekst(const string& pyetja) {
    while (true) {
        cout << pyetja;
        string teksti = lexoRresht();
        size_t fillimi = teksti.find_first_not_of(" \t\r");
        if (fillimi == string::npos) {
            cout << "Kjo fushe nuk mund te jete bosh.\n";
        }
        else if (teksti.find(';') != string::npos) {
            // ; perdoret per ndarjen e fushave ne skedar
            cout << "Mos e perdor shenjen ; ne tekst.\n";
        }
        else {
            size_t fundi = teksti.find_last_not_of(" \t\r");
            return teksti.substr(fillimi, fundi - fillimi + 1);
        }
    }
}

// Ndan nje rresht te skedarit ne fusha, sipas shenjes ;
static vector<string> ndajFushat(const string& rreshti) {
    vector<string> fushat;
    istringstream rrjedha(rreshti);
    string fusha;
    while (getline(rrjedha, fusha, ';')) {
        fushat.push_back(fusha);
    }
    return fushat;
}

// Kthen tekstin ne numer, false nese teksti nuk eshte numer
static bool neNumer(const string& teksti, int& numri) {
    istringstream rrjedha(teksti);
    return static_cast<bool>(rrjedha >> numri);
}

// Konstruktori i Klubit, kur krijojme klubin, ai automatikisht lexon nga file
Klubi::Klubi(string emri) : emriKlubit(emri) {
    lexoNgaSkedari();
}

void Klubi::vendosTrajner(const Trajneri& t) {
    trajneri = t;
    ruajNeSkedar();
}

void Klubi::shtoLojtar(const Lojtari& l) {
    listaLojtareve.push_back(l);
    ruajNeSkedar(); // Ruan automatikisht ne file
}

void Klubi::shtoNdeshje(const Ndeshja& n) {
    listaNdeshjeve.push_back(n);
    ruajNeSkedar(); // Ruan automatikisht ne file
}

// polimorfizem dinamik
void Klubi::shfaqLojtaret() const {
    cout << "\n--- LISTA E LOJTAREVE ---\n";
    for (const auto& lojtari : listaLojtareve) {
        // krijojme nje pointer te klases baze Personi qe tregon te lojtari
        // kodi gjen qe ky eshte lojtar dhe therret funksionin e duhur
        const Personi* p = &lojtari;
        p->printo();
    }
}

// perdorim i operator overloading
void Klubi::shfaqNdeshjet() const {
    cout << "\n--- HISTORIKU I NDESHJEVE ---\n";
    for (const auto& ndeshja : listaNdeshjeve) {
        cout << ndeshja << endl; // Ketu thirret operatori <<
    }
}

// DATA AGGREGATION, perpunimi i te dhenave te grumbulluara
void Klubi::shfaqPermbledhjen() const {
    int totalGola = 0, totalAsistime = 0, fitore = 0, barazime = 0, humbje = 0;

    // Mbledh statistikat nga cdo lojtar ne listen e vektorit
    for (const auto& l : listaLojtareve) {
        totalGola += l.stats.gola;
        totalAsistime += l.stats.asistime;
    }

    // Analizon rezultatet e ndeshjeve per te nxjerre bilancin e sezonit
    for (const auto& n : listaNdeshjeve) {
        if (n.golaNe > n.golaKunder) fitore++;
        else if (n.golaNe == n.golaKunder) barazime++;
        else humbje++;
    }

    cout << "\n======================================\n";
    cout << " PERMBLEDHJA E SEZONIT: " << emriKlubit << "\n";
    cout << "======================================\n";
    cout << "Gola total te shenuar: " << totalGola << " | Asistime total: " << totalAsistime << "\n";
    cout << "Ndeshje: " << fitore << " Fitore, " << barazime << " Barazime, " << humbje << " Humbje\n";
}

void Klubi::shfaqTrajnerin() const {
    trajneri.printo();
}

// WRITE FILES Shkrimi i te dhenave ne file tekst (.txt)
void Klubi::ruajNeSkedar() const {
    ofstream fLojtaret("lojtaret.txt"); // Hap file per shkrim
    for (const auto& l : listaLojtareve) {
        // Shkruan te dhenat te ndara me ; (hapesira lejohet brenda emrit)
        fLojtaret << l.getEmri() << ";" << l.getMosha() << ";" << l.getNumri() << ";"
            << l.getPozicioni() << ";" << l.stats.gola << ";" << l.stats.asistime << ";" << l.stats.ndeshje << "\n";
    }
    fLojtaret.close();

    ofstream fNdeshjet("ndeshjet.txt");
    for (const auto& n : listaNdeshjeve) {
        fNdeshjet << n.kundershtari << ";" << n.golaNe << ";" << n.golaKunder << "\n";
    }
    fNdeshjet.close();

    ofstream fTrajneri("trajneri.txt");
    fTrajneri << trajneri.getEmri() << ";" << trajneri.getMosha() << ";" << trajneri.getEksperienca() << "\n";
    fTrajneri.close();

    if (!fLojtaret || !fNdeshjet || !fTrajneri) {
        cout << "Kujdes: te dhenat nuk u ruajten ne skedar!\n";
    }
}

// READ FILES Leximi i te dhenave nga file tekst (.txt)
void Klubi::lexoNgaSkedari() {
    string rreshti;
    int teGabuar = 0;

    ifstream fLojtaret("lojtaret.txt"); // Hap file per lexim
    // Lexon rresht per rresht deri ne fund te file
    while (getline(fLojtaret, rreshti)) {
        vector<string> f = ndajFushat(rreshti);
        int mosha, numri, g, a, n;
        if (f.size() == 7 && neNumer(f[1], mosha) && neNumer(f[2], numri)
            && neNumer(f[4], g) && neNumer(f[5], a) && neNumer(f[6], n)) {
            // Shton lojtarin e lexuar ne memorie
            listaLojtareve.push_back(Lojtari(f[0], mosha, numri, f[3], Statistika(g, a, n)));
        }
        else teGabuar++;
    }

    ifstream fNdeshjet("ndeshjet.txt");
    while (getline(fNdeshjet, rreshti)) {
        vector<string> f = ndajFushat(rreshti);
        int gNe, gKu;
        if (f.size() == 3 && neNumer(f[1], gNe) && neNumer(f[2], gKu)) {
            listaNdeshjeve.push_back(Ndeshja(f[0], gNe, gKu));
        }
        else teGabuar++;
    }

    ifstream fTrajneri("trajneri.txt");
    if (getline(fTrajneri, rreshti)) {
        vector<string> f = ndajFushat(rreshti);
        int mosha, eksperienca;
        if (f.size() == 3 && neNumer(f[1], mosha) && neNumer(f[2], eksperienca)) {
            trajneri = Trajneri(f[0], mosha, eksperienca);
        }
        else teGabuar++;
    }

    if (teGabuar > 0) {
        cout << "Kujdes: " << teGabuar << " rreshta te skedareve nuk u lexuan dot.\n";
    }
}
