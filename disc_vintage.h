#include "disc.h"
#include <string>

using namespace std;
using namespace std::chrono;

class Disc_Vintage:public Disc{
    bool mint;
    double cora; //coeficient de raritare
public:
    Disc_Vintage();
    Disc_Vintage(string, double, int, string, string, string, year_month_day, string, bool, double);
    Disc_Vintage(const Disc_Vintage&);
    ~Disc_Vintage() {};
    inline bool is_mint() const
    {
        return mint;
    };
    double getPretTotalUnitate() const override{
        return Disc::getPretTotalUnitate() + 15 * cora;
    }
    void afisare(ostream&) const;

    friend istream& operator>>(istream&, Disc_Vintage&);
};

class RaretyException: public exception{
    string message;
public:
    RaretyException(double& coeff)
    {
        message = to_string(coeff) + " nu este intre 1 si 5.\n";
    }
    const char* what() const noexcept override
    {
        return message.c_str();
    };
};
