#include "angajat.h"


class Manager:public Angajat
{
public:
    Manager();
    Manager(string, string, string, year_month_day);
    Manager(vector<string> &&);
    Manager(const Manager &);
    ~Manager() {};

    void afisare(ostream &) const override;
    void afisare_raport(ostream &) const override;
    double currentSalary(vector<shared_ptr<Produs>> &, vector<Comanda> &) const override;
    friend istream& operator>>(istream&, Manager&);
};
