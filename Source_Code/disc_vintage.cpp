#include "disc_vintage.h"

using namespace std;
using namespace std::chrono;

Disc_Vintage::Disc_Vintage()
{
    Produs::index++;
    cod = "vintage_" + to_string(Produs::index);
    mint = true;
    cora = 1.00;
}

Disc_Vintage::Disc_Vintage(string name, double price, int stock,
             string label, string band, string album_name,
             year_month_day date, string type, bool menta,
             double coeff):Disc(name, price, stock, label, band, album_name, date, type), mint(menta)
{
    cod = "vintage_" + to_string(Produs::index);
    if(coeff < 1.00 || coeff > 5.00)
        throw RaretyException(coeff);
    cora = coeff;
};

Disc_Vintage::Disc_Vintage(const Disc_Vintage &disc):Disc_Vintage(disc.nume, disc.pret, disc.numar_stoc,
                                                    disc.casa, disc.trupa, disc.nume_album,
                                                    disc.date_release, disc.tip, disc.mint, disc.cora){};

void Disc_Vintage::afisare(ostream &dev) const
{
    Disc::afisare(dev);
    if(mint)
        dev << "Este mint." << endl;
    else
        dev << "Nu este mint." << endl;
    dev << "Coeficient de raritate: " << cora << endl;
}


istream& operator>>(istream& dev, Disc_Vintage& disc) {
    dev >> static_cast<Disc&>(disc);
    dev >> disc.mint;
    dev >> disc.cora;
    if(disc.cora < 1 || disc.cora > 5)
        throw RaretyException(disc.cora);

    return dev;
}
