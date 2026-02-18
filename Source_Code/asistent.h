#include "angajat.h"

class Asistent:public Angajat
{
public:
    Asistent();
    Asistent(string, string, string, year_month_day);
    Asistent(vector<string> &&);
    Asistent(const Asistent &);
    ~Asistent() {};

    void afisare(ostream &) const override;
    void afisare_raport(ostream &) const override;
    double currentSalary(vector<shared_ptr<Produs>> &, vector<Comanda>&) const override;

    friend istream& operator>>(istream&, Asistent&);
};

