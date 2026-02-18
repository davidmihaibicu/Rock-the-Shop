#include "produs.h"

class Cloth:public Produs
{
    string marca;
    string culoare;
public:
    Cloth();
    Cloth(string, double, int, string, string);
    Cloth(const Cloth&);
    ~Cloth() {};
    double getPretTotalUnitate() const override
    {
        return pret + 20;
    };
    void afisare(ostream&) const override;

    friend istream& operator>>(istream&, Cloth&);
};
