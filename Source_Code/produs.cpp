#include <iostream>
#include <string>
#include "produs.h"

using namespace std;

int Produs::index = 0;

Produs::Produs()
{
    Produs::index ++;
    cod = string("produs_") + to_string(index);
    nume = "produs";
    pret = 0.00;
    numar_stoc = 0;
};

Produs::Produs(string name, double price, int nr_stock):nume(name), pret(price){
    Produs::index ++;
    cod = string("produs_") + to_string(index);
    if(nr_stock < 0)
        throw StockException(nr_stock, name);
    else
        numar_stoc = nr_stock;
}
;
Produs::Produs(const Produs &product):Produs(product.nume, product.pret, product.numar_stoc){};

void Produs::setNumarStoc(int &nr)
{
    if(nr < 0)
        throw StockException(nr, nume);
    else
        numar_stoc = nr;
}
