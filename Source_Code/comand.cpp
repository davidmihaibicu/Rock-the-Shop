#include "comand.h"

Comanda::Comanda()
{
    starter = 0;
}

// Constructorul de copiere trebuie să copieze exact id-ul primit
Comanda::Comanda(const Comanda &comand):products(comand.products),moment(comand.moment),process_duration(comand.process_duration),starter(comand.starter),id(comand.id){};

// La fel și pentru constructorul cu parametri
Comanda::Comanda(vector<pair<string,int>> produse, year_month_day rmoment, seconds durata, string ID):products(produse),moment(rmoment),process_duration(durata),starter(0),id(ID){};

bool Comanda::isInStock(vector<shared_ptr<Produs>> &stock) const
{
    for(auto i : products)
    {
        bool found = false;
        for(auto j : stock)
            if(i.first == j->getCod())
            {
                found = true;
                if(j->getNumarStoc() < i.second)
                    return false;
            }
        if(!found) return false;  // produsul nu există în stoc
    }
    return true;
}

int Comanda::ok(vector<shared_ptr<Produs>> &stock) const
{
    // Inițializăm contoarele
    int disks = 0;
    int cloths = 0;
    bool product_exists = false;

    // Numărăm produsele din comandă
    for(const auto& i : products) {
        bool found = false;
        for(const auto& j : stock) {
            if(i.first == j->getCod()) {
                found = true;
                if(i.first.find("disc") != string::npos || i.first.find("vintage") != string::npos)
                    disks += i.second;
                if(i.first.find("cloth") != string::npos)
                    cloths += i.second;
            }
        }
        if(!found) product_exists = true;
    }

    // Verificăm condițiile și construim codul de eroare
    int cod_eroare = 0;

    // 1 - produs inexistent
    if(product_exists)
        return 1;

    // 2 - prea multe discuri (> 5)
    if(disks > 5)
        cod_eroare = cod_eroare == 0 ? 2 : cod_eroare * 10 + 2;

    // 3 - prea multe haine (> 3)
    if(cloths > 3)
        cod_eroare = cod_eroare == 0 ? 3 : cod_eroare * 10 + 3;

    // 4 - preț prea mic (< 100)
    if(getPretBaza(stock) < 100)
        cod_eroare = cod_eroare == 0 ? 4 : cod_eroare * 10 + 4;

    return cod_eroare; // 0 dacă totul e ok, altfel codul de eroare
}

double Comanda::getPretBaza(vector<shared_ptr<Produs>> &stock) const
{
    double pret = 0;
    for(auto i : products)
        for(auto j : stock)
            if(i.first == j->getCod())
                pret += (j->getPretBazaUnitate() * i.second);
    return pret;
}

double Comanda::getPretTotal(vector<shared_ptr<Produs>> &stock) const
{
    double pret = 0;
    for(auto i : products)
        for(auto j : stock)
            if(i.first == j->getCod() && i.second <= j->getNumarStoc())
                pret += (j->getPretTotalUnitate() * i.second);
    return pret;
}

bool operator==(const Comanda &a, const Comanda &b)
{
    return (a.products == b.products) &&
           (a.process_duration == b.process_duration) &&
           (a.moment == b.moment);
}

istream& operator>>(istream &dev, Comanda &comand)
{
    int n;

    if(!(dev >> n)) {
        dev.setstate(ios::failbit);
        return dev;
    }

    comand.products.clear();

    string id;
    int nr_bucati;
    for(int i = 0; i < n; i ++)
    {
        if(!(dev >> id >> nr_bucati)) {
            dev.setstate(ios::failbit);
            return dev;
        }
        comand.products.push_back(pair<string,int>(id, nr_bucati));
    }

    string date;
    if(!(dev >> date)) {
        dev.setstate(ios::failbit);
        return dev;
    }
    comand.moment = convert(date);

    int secunde;
    if(!(dev >> secunde)) {
        dev.setstate(ios::failbit);
        return dev;
    }
    comand.process_duration = seconds(secunde);

    if(!(dev >> comand.id))
    {
        dev.setstate(ios::failbit);
        return dev;
    }
    return dev;
}
