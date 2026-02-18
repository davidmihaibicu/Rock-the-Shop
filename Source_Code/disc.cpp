#include "disc.h"
#include <sstream>

using namespace std;
using namespace std::chrono;

Disc::Disc()
{
    Produs::index++;
    cod = "disc_" + to_string(Produs::index);
    nume = "disc";
    casa = trupa = nume_album = "000";
    tip = "CD";
    date_release = year_month_day(year(2025), month(1), day(12));
}

year_month_day convert(string& date)
{
    stringstream ss(date);
    string zi, luna, an;
    if(date[4] != '-' || date[7] != '-')
        throw invalid_argument(date + " e un format invalid.");
    getline(ss, an, '-');
    getline(ss, luna, '-');
    getline(ss, zi, '-');
    return year_month_day(year(stoi(an)), month(stoi(luna)), day(stoi(zi)));
}

Disc::Disc(string name, double price, int stock,
           string label, string band, string album_name,
           year_month_day date, string type):Produs(name, price, stock),casa(label), trupa(band), nume_album(album_name), date_release(date)
{
    cod = string("disc_") + to_string(Produs::index);
    if(type != "CD" && type != "Vinil")
        throw TypeException(type);
    tip = type;
};

Disc::Disc(const Disc &disc):Disc(disc.nume, disc.pret, disc.numar_stoc, disc.casa, disc.trupa, disc.nume_album, disc.date_release, disc.tip){};

void Disc::afisare(ostream &dev) const
{
    dev << nume << endl;
    dev << "Cod: " << cod << endl;
    dev << "Pret: " << pret << endl;
    dev << "Valabilitate stoc: " << numar_stoc << " bucati" << endl;
    dev << "Casa de discuri: " << casa << endl;
    dev << "Trupa: " << trupa << endl;
    dev << "Nume album: " << nume_album << endl;
    dev << "Data lansarii: " << date_release << endl;
    dev << "Tip disc: " << tip << endl;
};


istream& operator>>(istream& dev, Disc& disc) {
    dev >> disc.nume;
    dev >> disc.pret;
    if(disc.pret < 0)
        throw invalid_argument("Pretul nu poate fi negativ");

    // Citim numărul din stoc
    dev >> disc.numar_stoc;
    if(disc.numar_stoc < 0)
        throw StockException(disc.numar_stoc, disc.nume);
    dev >> disc.casa;
    dev >> disc.trupa;
    dev >> disc.nume_album;
    string date;
    dev >> date;
    disc.date_release = convert(date);
    dev >> disc.tip;
    if(disc.tip != "CD" && disc.tip != "Vinil")
        throw TypeException(disc.tip);

    return dev;
}
