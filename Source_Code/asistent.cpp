#include "asistent.h"

Asistent::Asistent()
{
    indexEm ++;
    id = "asistent_" + to_string(indexEm);
    nume = "000";
    prenume = "000";
    CNP = "0000000000000";
    employ_date = year_month_day(floor<days>(system_clock::now()));
}

Asistent::Asistent(string fname, string lname, string cnp, year_month_day date):Angajat(fname,lname,cnp,date)
{
    id = "asistent_" + to_string(indexEm);
};

Asistent::Asistent(const Asistent &asis):Asistent(asis.nume, asis.prenume, asis.CNP, asis.employ_date) {};

double Asistent::currentSalary(vector<shared_ptr<Produs>> &stoc, vector<Comanda> &commands) const
{
    year_month_day now(floor<days>(system_clock::now()));
    return (3500 + 100 * yearExperience()) * 0.75 + static_cast<int>(now.month() == getBirthdate().month()) * 100;
}

void Asistent::afisare(ostream &dev) const
{
    dev << "ID: " << id << endl;
    dev << "Nume complet: " << nume << " " << prenume << endl;
    dev << "CNP: " << CNP << endl;
    dev << "Data Angajarii: " << employ_date << endl;
}

void Asistent::afisare_raport(ostream &dev) const
{
    dev << id << ',' << nume << ',' << prenume << ',' << CNP << ',' << employ_date << endl;
}

istream& operator>>(istream& dev, Asistent& asistent) {
    dev >> asistent.nume;
    if(asistent.nume.size() > 30 || asistent.nume.size() < 3)
        throw nameException(asistent.nume);

    dev >> asistent.prenume;
    if(asistent.prenume.size() > 30 || asistent.prenume.size() < 3)
        throw nameException(asistent.prenume);

    dev >> asistent.CNP;
    if(!checkCNP(asistent.CNP))
        throw CNPException(asistent.CNP);

    string date;
    dev >> date;
    asistent.employ_date = convert(date);

    return dev;
}
