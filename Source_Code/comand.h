#pragma once
#include <vector>
#include <memory>
#include <utility>
#include <chrono>
#include "produs.h"
#include "disc.h"

using namespace std;
using namespace std::chrono;

class Comanda
{
    string id;
    vector<pair<string,int>> products; //retinem id-ul si nr de bucati
    year_month_day moment;
    seconds process_duration;
    int starter; //momentul în care comanda începe să fie procesata
    bool isInStock(vector<shared_ptr<Produs>> &) const;

public:
    Comanda();
    Comanda(vector<pair<string,int>> , year_month_day, seconds, string);
    Comanda(const Comanda&);
    double getPretBaza(vector<shared_ptr<Produs>> &) const;
    double getPretTotal(vector<shared_ptr<Produs>> &) const;
    inline string getID() const
    {
        return id;
    };
    inline seconds getDuration() const
    {
        return process_duration;
    };
    inline void setStarter(const int &bucla)
    {
        starter = bucla;
    }
    inline int getStarter() const
    {
        return starter;
    }
    inline const vector<pair<string,int>>& getProducts() const {
        return products;
    }
    int ok(vector<shared_ptr<Produs>> &) const;

    friend istream& operator>>(istream&, Comanda&);
    friend bool operator==(const Comanda&, const Comanda&);
    friend ostream& operator<<(ostream&, const Comanda&);
};

