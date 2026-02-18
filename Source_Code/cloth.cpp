#include "cloth.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

Cloth::Cloth()
{
    Produs::index ++;
    cod = string("cloth_") + to_string(Produs::index);
    nume = "cloth";
    pret = 0.00;
    numar_stoc = 0;
};

Cloth::Cloth(string name, double price, int stock, string mark, string color):Produs(name, price, stock), marca(mark), culoare(color)
{
    cod = string("cloth_") + to_string(Produs::index);
};

Cloth::Cloth(const Cloth &cloth):Cloth(cloth.nume, cloth.pret, cloth.numar_stoc, cloth.marca, cloth.culoare){};

void Cloth::afisare(ostream &dev) const
{
    dev << nume << endl << "Cod: " << cod << endl;
    dev << "Pret: " << pret << endl << "Valabilitate stoc: " << numar_stoc << " bucati" << endl;
    dev << "Marca: " << marca << endl;
    dev << "Culoare: " << culoare << endl;
}


istream& operator>>(istream& dev, Cloth& cloth) {
    dev >> cloth.nume;
    dev >> cloth.pret;
    if(cloth.pret < 0)
        throw invalid_argument("Pretul nu poate fi negativ");
    dev >> cloth.numar_stoc;
    if(cloth.numar_stoc < 0)
        throw StockException(cloth.numar_stoc, cloth.nume);
    dev >> cloth.marca;
    dev >> cloth.culoare;

    return dev;
}
