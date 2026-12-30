#include <iostream>
#include "Klubi.h"

using namespace std;

// Funksioni i menus jashte klasave qe pranon klubin si reference me &
void menu(Klubi& k) {
    int zgjedhja;
    do {
        cout << "\n===== MENU E MENAXHIMIT =====\n";
        cout << "1. Shto Lojtar\n";
        cout << "2. Shfaq Lojtaret\n";
        cout << "3. Shto Ndeshje\n";
        cout << "4. Shfaq Ndeshjet\n";
        cout << "5. Shfaq Trajnerin\n";
        cout << "6. Shfaq Permbledhjen e Sezonit\n";
        cout << "7. Ndrysho Trajnerin\n";
        cout << "0. Dil\n";
        zgjedhja = lexoNumer("Zgjedhja: ", 0, 7);

        switch (zgjedhja) {
        case 1: {
            string emri = lexoTekst("Emri: ");
            int mosha = lexoNumer("Mosha: ", 5, 100);
            int numri = lexoNumer("Numri: ", 1, 99);
            string pozicioni = lexoTekst("Pozicioni: ");
            Statistika s;
            s.lexo();
            // Krijimi i objektit permes konstruktorit me parametra
            Lojtari l(emri, mosha, numri, pozicioni, s);
            k.shtoLojtar(l);
            break;
        }
        case 2: k.shfaqLojtaret(); break;
        case 3: {
            string kund = lexoTekst("Kundershtari: ");
            int gNe = lexoNumer("Golat tona: ", 0, 100);
            int gKu = lexoNumer("Golat e kundershtarit: ", 0, 100);
            k.shtoNdeshje(Ndeshja(kund, gNe, gKu));
            break;
        }
        case 4: k.shfaqNdeshjet(); break;
        case 5: k.shfaqTrajnerin(); break;
        case 6: k.shfaqPermbledhjen(); break;
        case 7: {
            string emri = lexoTekst("Emri: ");
            int mosha = lexoNumer("Mosha: ", 18, 100);
            int eksperienca = lexoNumer("Eksperienca (vite): ", 0, 80);
            k.vendosTrajner(Trajneri(emri, mosha, eksperienca));
            break;
        }
        case 0: cout << "Duke u mbyllur...\n"; break;
        }
    } while (zgjedhja != 0);
}

// Pika kryesore e nisjes se programit
int main() {
    // krijimi i objektit kryesor te Klubit, qe lexon edhe te dhenat e ruajtura
    Klubi klubi("FC Studenti");

    // Nisja e menus
    menu(klubi);

    return 0;
}
