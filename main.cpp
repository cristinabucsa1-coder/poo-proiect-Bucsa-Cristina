
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

// CLASA DE BAZA
class Produs {
protected:
    int id;
    string nume;
    double pret;

    static int nrProduse;

public:
    // Constructor implicit
    Produs() {
        id = 0;
        nume = "Necunoscut";
        pret = 1;
        nrProduse++;
    }

    // Constructor cu parametri
    Produs(int id, string nume, double pret) {
        this->id = id;
        this->nume = nume;
        this->pret = pret;
        nrProduse++;
    }

    // Constructor de copiere
    Produs(const Produs& p) {
        id = p.id;
        nume = p.nume;
        pret = p.pret;
        nrProduse++;
    }

    int getId() const {
        return id;
    }

    string getNume() const {
        return nume;
    }

    double getPret() const {
        return pret;
    }

    bool setPret(double pret) {
        if (pret <= 0)
            return false;

        this->pret = pret;
        return true;
    }

    bool setNume(string nume) {
        if (nume.empty())
            return false;

        this->nume = nume;
        return true;
    }

    static int getNrProduse() {
        return nrProduse;
    }

    virtual string getTip() const {
        return "Produs";
    }

    // Metoda care va fi redefinita
    virtual void afisare(ostream& out) const {
        out << id << " " << nume << " " << pret << " lei";
    }

    virtual ~Produs() {
        cout << "Produsul " << nume << " a fost sters.\n";
    }
};

int Produs::nrProduse = 0;


// CLASA DERIVATA 1
class ProdusAlimentar : public Produs {
private:
    int anExpirare;

public:
    ProdusAlimentar(int id, string nume, double pret, int an)
        : Produs(id, nume, pret) {
        anExpirare = an;
    }

    string getTip() const override {
        return "Alimentar";
    }

    void afisare(ostream& out) const override {
        Produs::afisare(out);
        out << " | Expira in: " << anExpirare;
    }
};


// CLASA DERIVATA 2
class ProdusElectronic : public Produs {
private:
    int garantie;

public:
    ProdusElectronic(int id, string nume, double pret, int garantie)
        : Produs(id, nume, pret) {
        this->garantie = garantie;
    }

    string getTip() const override {
        return "Electronic";
    }

    void afisare(ostream& out) const override {
        Produs::afisare(out);
        out << " | Garantie: " << garantie << " luni";
    }
};


// CLASA MAGAZIN
class Magazin {
private:
    vector<Produs*> produse;

    Produs* cautaId(int id) const {
        for (Produs* p : produse) {
            if (p->getId() == id)
                return p;
        }
        return nullptr;
    }

public:

    // Citire din fisier
    void citesteFisier() {
        ifstream f("date.in");

        if (!f) {
            cout << "Fisierul date.in nu exista!\n";
            return;
        }

        int id, extra;
        double pret;
        string nume;
        char tip;

        while (f >> id >> tip >> nume >> pret >> extra) {

            if (id <= 0 || pret <= 0 || extra <= 0)
                continue;

            if (cautaId(id) != nullptr)
                continue;

            if (tip == 'A')
                produse.push_back(
                    new ProdusAlimentar(id, nume, pret, extra)
                );

            else if (tip == 'E')
                produse.push_back(
                    new ProdusElectronic(id, nume, pret, extra)
                );
        }

        f.close();
    }

    // Adaugare
    void adauga(Produs* p) {
        if (cautaId(p->getId()) != nullptr) {
            cout << "ID-ul exista deja!\n";
            delete p;
            return;
        }

        produse.push_back(p);
        cout << "Produs adaugat!\n";
    }

    // Afisare
    void afisare() const {
        if (produse.empty()) {
            cout << "Magazinul este gol.\n";
            return;
        }

        for (Produs* p : produse) {
            cout << "[" << p->getTip() << "] ";
            p->afisare(cout);
            cout << "\n";
        }
    }

    // Supraincarcare: afisare dupa ID
    void afisare(int id) const {
        Produs* p = cautaId(id);

        if (p == nullptr) {
            cout << "Produsul nu exista!\n";
            return;
        }

        p->afisare(cout);
        cout << "\n";
    }

    // Cautare
    void cautare(int id) const {
        afisare(id);
    }

    // Modificare pret
    void modificare(int id, double pretNou) {
        Produs* p = cautaId(id);

        if (p == nullptr) {
            cout << "Produsul nu exista!\n";
            return;
        }

        if (p->setPret(pretNou))
            cout << "Pret modificat!\n";
        else
            cout << "Pret invalid!\n";
    }

    // Stergere
    void stergere(int id) {
        for (int i = 0; i < (int)produse.size(); i++) {

            if (produse[i]->getId() == id) {
                delete produse[i];

                produse.erase(produse.begin() + i);

                cout << "Produs sters!\n";
                return;
            }
        }

        cout << "Produsul nu exista!\n";
    }

    // Statistici
    void statistici() const {
        if (produse.empty()) {
            cout << "Nu exista produse.\n";
            return;
        }

        double suma = 0;
        double maxim = 0;

        for (Produs* p : produse) {
            suma += p->getPret();

            if (p->getPret() > maxim)
                maxim = p->getPret();
        }

        cout << "Numar produse: " << produse.size() << "\n";
        cout << "Pret mediu: "
             << suma / produse.size() << " lei\n";
        cout << "Cel mai mare pret: " << maxim << " lei\n";
        cout << "Obiecte create: "
             << Produs::getNrProduse() << "\n";
    }

    // Salvare raport
    void raport() const {
        ofstream f("raport.out");

        if (!f) {
            cout << "Eroare la crearea raportului!\n";
            return;
        }

        for (Produs* p : produse) {
            f << "[" << p->getTip() << "] ";
            p->afisare(f);
            f << "\n";
        }

        f.close();
        cout << "Raport salvat!\n";
    }

    // Destructorul magazinului
    ~Magazin() {
        for (Produs* p : produse)
            delete p;
    }
};


// PROGRAMUL PRINCIPAL
// Functia principala a programului
int main() {

    Magazin magazin;

    magazin.citesteFisier();

    int optiune;

    do {
        cout << "\n===== MAGAZIN ONLINE =====\n";
        cout << "1. Afisare produse\n";
        cout << "2. Adaugare produs\n";
        cout << "3. Cautare produs\n";
        cout << "4. Modificare pret\n";
        cout << "5. Stergere produs\n";
        cout << "6. Statistici\n";
        cout << "7. Salvare raport\n";
        cout << "0. Iesire\n";

        cout << "Alege optiunea: ";

        if (!(cin >> optiune)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Introduceti un numar!\n";
            continue;
        }

        int id;
        double pret;

        switch (optiune) {

        case 1:
            magazin.afisare();
            break;

        case 2: {
            int tip, extra;
            string nume;

            cout << "Tip (1-Alimentar, 2-Electronic): ";
            cin >> tip;

            cout << "ID: ";
            cin >> id;

            cout << "Nume (fara spatii): ";
            cin >> nume;

            cout << "Pret: ";
            cin >> pret;

            cout << "An expirare / garantie in luni: ";
            cin >> extra;

            if (id <= 0 || pret <= 0 || extra <= 0) {
                cout << "Date invalide!\n";
                break;
            }

            if (tip == 1) {
                magazin.adauga(
                    new ProdusAlimentar(id, nume, pret, extra)
                );
            }
            else if (tip == 2) {
                magazin.adauga(
                    new ProdusElectronic(id, nume, pret, extra)
                );
            }
            else {
                cout << "Tip invalid!\n";
            }

            break;
        }

        case 3:
            cout << "Introdu ID-ul: ";
            cin >> id;
            magazin.cautare(id);
            break;

        case 4:
            cout << "ID produs: ";
            cin >> id;
            cout << "Pret nou: ";
            cin >> pret;
            magazin.modificare(id, pret);
            break;

        case 5:
            cout << "ID produs: ";
            cin >> id;
            magazin.stergere(id);
            break;

        case 6:
            magazin.statistici();
            break;

        case 7:
            magazin.raport();
            break;

        case 0:
            cout << "La revedere!\n";
            break;

        default:
            cout << "Optiune inexistenta!\n";
        }

    } while (optiune != 0);

    return 0;
}
