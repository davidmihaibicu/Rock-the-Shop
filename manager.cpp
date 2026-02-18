#include "manager.h"

Manager::Manager()
{
    indexEm ++;
    id = "manager_" + to_string(indexEm);
    nume = "000";
    prenume = "000";
    CNP = "0000000000000";
    employ_date = year_month_day(floor<days>(system_clock::now()));
}

Manager::Manager(string fname, string lname, string cnp, year_month_day date):Angajat(fname,lname,cnp,date)
{
    id = "manager_" + to_string(indexEm);
};

Manager::Manager(const Manager &manager):Manager(manager.nume, manager.prenume, manager.CNP, manager.employ_date) {};

double Manager::currentSalary(vector<shared_ptr<Produs>> &stoc, vector<Comanda> &commands) const
{
    return (3500 + 100 * this->yearExperience()) * 1.25;
}

void Manager::afisare(ostream &dev) const
{
    dev << "ID: " << id << endl;
    dev << "Nume complet: " << nume << " " << prenume << endl;
    dev << "CNP: " << CNP << endl;
    dev << "Data Angajarii: " << employ_date << endl;
}

void Manager::afisare_raport(ostream &dev) const
{
    dev << id << ',' << nume << ',' << prenume << ',' << CNP << ',' << employ_date << endl;
}

istream& operator>>(istream& dev, Manager& manager) {
    dev >> manager.nume;
    if(manager.nume.size() > 30 || manager.nume.size() < 3)
        throw nameException(manager.nume);

    dev >> manager.prenume;
    if(manager.prenume.size() > 30 || manager.prenume.size() < 3)
        throw nameException(manager.prenume);

    dev >> manager.CNP;
    if(!checkCNP(manager.CNP))
        throw CNPException(manager.CNP);

    string date;
    dev >> date;
    manager.employ_date = convert(date);

    return dev;
}
